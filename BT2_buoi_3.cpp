#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

#define PI 3.14159265

// Lớp Điểm để hỗ trợ tọa độ
class cDiem {
public:
    float x, y;
    void Nhap() { cin >> x >> y; }
    void Xuat() { cout << "(" << x << "," << y << ")"; }
    void TinhTien(float dx, float dy) { x += dx; y += dy; }
    void Quay(float rad) {
        float x_old = x, y_old = y;
        x = x_old * cos(rad) - y_old * sin(rad);
        y = x_old * sin(rad) + y_old * cos(rad);
    }
};

// Lớp Đa Giác
class cDaGiac {
private:
    int n;             // Số đỉnh
    cDiem* dsDinh;     // Mảng động chứa các đỉnh

public:
    // Constructor
    cDaGiac() {
        n = 0;
        dsDinh = nullptr;
    }

    // Destructor: Rất quan trọng để tránh rò rỉ bộ nhớ
    ~cDaGiac() {
        delete[] dsDinh;
    }

    void Nhap() {
        do {
            cout << "Nhap so dinh cua da giac (n > 2): ";
            cin >> n;
        } while (n <= 2);

        dsDinh = new cDiem[n];
        for (int i = 0; i < n; i++) {
            cout << "Nhap toa do dinh thu " << i + 1 << " (x y): ";
            dsDinh[i].Nhap();
        }
    }

    void Xuat() {
        cout << "Da giac co " << n << " dinh: ";
        for (int i = 0; i < n; i++) {
            dsDinh[i].Xuat();
            if (i < n - 1) cout << ", ";
        }
        cout << endl;
    }

    float TinhChuVi() {
        float chuVi = 0;
        for (int i = 0; i < n; i++) {
            int tiepTheo = (i + 1) % n; // Đỉnh cuối nối lại đỉnh đầu
            chuVi += sqrt(pow(dsDinh[i].x - dsDinh[tiepTheo].x, 2) + 
                          pow(dsDinh[i].y - dsDinh[tiepTheo].y, 2));
        }
        return chuVi;
    }

    void TinhTien(float dx, float dy) {
        for (int i = 0; i < n; i++) {
            dsDinh[i].TinhTien(dx, dy);
        }
    }

    void Quay(float gocDegree) {
        float rad = gocDegree * PI / 180.0;
        for (int i = 0; i < n; i++) {
            dsDinh[i].Quay(rad);
        }
    }

    void PhongTo(float k) {
        // Tìm trọng tâm G của đa giác để phóng to tại chỗ
        float gx = 0, gy = 0;
        for (int i = 0; i < n; i++) {
            gx += dsDinh[i].x;
            gy += dsDinh[i].y;
        }
        gx /= n; gy /= n;

        for (int i = 0; i < n; i++) {
            dsDinh[i].x = gx + (dsDinh[i].x - gx) * k;
            dsDinh[i].y = gy + (dsDinh[i].y - gy) * k;
        }
    }
};

// Hàm Main minh họa và kiểm thử
int main() {
    cDaGiac dg;

    cout << "--- Kiem thu lop Da Giac ---\n";
    dg.Nhap();
    
    cout << "\nDu lieu vua nhap:\n";
    dg.Xuat();
    cout << "Chu vi: " << fixed << setprecision(2) << dg.TinhChuVi() << endl;

    cout << "\n--- Thuc hien bien doi ---\n";
    cout << "+ Tinh tien (3, -2)...\n";
    dg.TinhTien(3, -2);

    cout << "+ Quay 45 do...\n";
    dg.Quay(45);

    cout << "+ Phong to gap 1.5 lan...\n";
    dg.PhongTo(1.5);

    cout << "\nKet qua sau bien doi:\n";
    dg.Xuat();
    cout << "Chu vi moi: " << dg.TinhChuVi() << endl;
    system("pause");
    return 0;
}