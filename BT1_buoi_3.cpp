#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

#define PI 3.14159265358979323846

// =========================================================
// LỚP ĐIỂM (Hỗ trợ quản lý tọa độ và các phép biến đổi điểm)
// =========================================================
class cDiem {
private:
    float x, y;
public:
    void Nhap() {
        cin >> x >> y;
    }

    void Xuat() {
        cout << "(" << x << "," << y << ")";
    }

    void TinhTien(float dx, float dy) {
        x += dx;
        y += dy;
    }

    void Quay(float gocDegree) {
        float rad = gocDegree * PI / 180.0;
        float x_old = x;
        float y_old = y;
        x = x_old * cos(rad) - y_old * sin(rad);
        y = x_old * sin(rad) + y_old * cos(rad);
    }

    float KhoangCach(cDiem d2) {
        return sqrt(pow(x - d2.x, 2) + pow(y - d2.y, 2));
    }

    // Các hàm getter để phục vụ tính toán bên lớp Tam Giác
    float GetX() { return x; }
    float GetY() { return y; }
    void SetXY(float nx, float ny) { x = nx; y = ny; }
};

// =========================================================
// LỚP TAM GIÁC
// =========================================================
class cTamGiac {
private:
    cDiem A, B, C;

public:
    // Phương thức thiết lập (Constructor)
    cTamGiac() {}

    void Nhap() {
        bool hopLe = false;
        do {
            cout << "Nhap toa do dinh A (x y): "; A.Nhap();
            cout << "Nhap toa do dinh B (x y): "; B.Nhap();
            cout << "Nhap toa do dinh C (x y): "; C.Nhap();

            if (TinhDienTich() > 0) {
                hopLe = true;
            } else {
                cout << "ERORR: 3 diem thang hang hoac trung nhau. Vui lanh nhap lai!\n";
            }
        } while (!hopLe);
    }

    void Xuat() {
        cout << "Tam giac tao boi: A"; A.Xuat();
        cout << ", B"; B.Xuat();
        cout << ", C"; C.Xuat();
    }

    float TinhChuVi() {
        return A.KhoangCach(B) + B.KhoangCach(C) + C.KhoangCach(A);
    }

    float TinhDienTich() {
        float a = B.KhoangCach(C);
        float b = C.KhoangCach(A);
        float c = A.KhoangCach(B);
        float p = (a + b + c) / 2;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }

    void KiemTraLoaiTamGiac() {
        float a = B.KhoangCach(C);
        float b = C.KhoangCach(A);
        float c = A.KhoangCach(B);

        cout << "Loai tam giac: ";
        if (abs(a - b) < 0.001 && abs(b - c) < 0.001) {
            cout << "Tam giac Deu";
        } else if (abs(a * a + b * b - c * c) < 0.1 || abs(a * a + c * c - b * b) < 0.1 || abs(b * b + c * c - a * a) < 0.1) {
            if (abs(a - b) < 0.001 || abs(b - c) < 0.001 || abs(a - c) < 0.001)
                cout << "Tam giac Vuong Can";
            else
                cout << "Tam giac Vuong";
        } else if (abs(a - b) < 0.001 || abs(b - c) < 0.001 || abs(a - c) < 0.001) {
            cout << "Tam giac Can";
        } else {
            cout << "Tam giac Thuong";
        }
        cout << endl;
    }

    void TinhTien(float dx, float dy) {
        A.TinhTien(dx, dy);
        B.TinhTien(dx, dy);
        C.TinhTien(dx, dy);
    }

    void Quay(float gocDegree) {
        A.Quay(gocDegree);
        B.Quay(gocDegree);
        C.Quay(gocDegree);
    }

    void PhongTo(float k) {
        // Phong to dua tren trong tam G
        float gx = (A.GetX() + B.GetX() + C.GetX()) / 3;
        float gy = (A.GetY() + B.GetY() + C.GetY()) / 3;

        A.SetXY(gx + (A.GetX() - gx) * k, gy + (A.GetY() - gy) * k);
        B.SetXY(gx + (B.GetX() - gx) * k, gy + (B.GetY() - gy) * k);
        C.SetXY(gx + (C.GetX() - gx) * k, gy + (C.GetY() - gy) * k);
    }

    void ThuNho(float k) {
        if (k != 0) PhongTo(1.0 / k);
    }
};

// =========================================================
// CHƯƠNG TRÌNH CHÍNH
// =========================================================
int main() {
    cTamGiac tg;

    cout << "===== CHUONG TRINH QUAN LY TAM GIAC =====\n";
    tg.Nhap();

    cout << "\n--- Thong tin ban dau ---\n";
    tg.Xuat();
    cout << "\nChu vi: " << fixed << setprecision(2) << tg.TinhChuVi();
    cout << "\nDien tich: " << tg.TinhDienTich() << endl;
    tg.KiemTraLoaiTamGiac();

    cout << "\n--- Thuc hien bien doi ---\n";
    cout << "1. Tinh tien (dx=5, dy=5)...\n";
    tg.TinhTien(5, 5);

    cout << "2. Quay tam giac 90 do...\n";
    tg.Quay(90);

    cout << "3. Phong to tam giac gap 2 lan...\n";
    tg.PhongTo(2);

    cout << "\n--- Ket qua sau khi bien doi ---\n";
    tg.Xuat();
    cout << "\nChu vi moi: " << tg.TinhChuVi();
    cout << "\nDien tich moi: " << tg.TinhDienTich() << endl;
    system("pause");
    return 0;

}
