#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// =========================================================
// ĐỊNH NGHĨA LỚP cDaThuc
// =========================================================
class cDaThuc {
private:
    int iBac;       // Bậc của đa thức
    float* fHeSo;   // Mảng động chứa các hệ số a_n, a_{n-1}, ..., a_0

public:
    // Khởi tạo đa thức bậc 0
    cDaThuc() {
        iBac = 0;
        fHeSo = new float[1];
        fHeSo[0] = 0;
    }

    // Khởi tạo đa thức với bậc n cụ thể
    cDaThuc(int n) {
        iBac = n;
        fHeSo = new float[iBac + 1];
        for (int i = 0; i <= iBac; i++) fHeSo[i] = 0;
    }

    // Hàm hủy giải phóng bộ nhớ
    ~cDaThuc() {
        if (fHeSo != nullptr) {
            delete[] fHeSo;
        }
    }

    // Nhập đa thức
    void Nhap() {
        cout << "Nhap bac cua da thuc: ";
        cin >> iBac;
        if (fHeSo != nullptr) delete[] fHeSo;
        fHeSo = new float[iBac + 1];
        for (int i = iBac; i >= 0; i--) {
            cout << "Nhap he so cho x^" << i << ": ";
            cin >> fHeSo[i];
        }
    }

    // Xuất đa thức
    void Xuat() {
        bool first = true;
        for (int i = iBac; i >= 0; i--) {
            if (fHeSo[i] == 0) continue;
            
            if (!first && fHeSo[i] > 0) cout << " + ";
            if (fHeSo[i] < 0) cout << " - ";

            float absVal = abs(fHeSo[i]);
            if (absVal != 1 || i == 0) cout << absVal;
            
            if (i > 0) cout << "x";
            if (i > 1) cout << "^" << i;
            
            first = false;
        }
        if (first) cout << "0";
        cout << endl;
    }

    // Tính giá trị đa thức khi biết x
    float TinhGiaTri(float x) {
        float ketQua = 0;
        for (int i = 0; i <= iBac; i++) {
            ketQua += fHeSo[i] * pow(x, i);
        }
        return ketQua;
    }

    // Cộng hai đa thức
    cDaThuc Cong(const cDaThuc& dt) {
        int bacMax = max(iBac, dt.iBac);
        cDaThuc ketQua(bacMax);
        for (int i = 0; i <= bacMax; i++) {
            float h1 = (i <= iBac) ? fHeSo[i] : 0;
            float h2 = (i <= dt.iBac) ? dt.fHeSo[i] : 0;
            ketQua.fHeSo[i] = h1 + h2;
        }
        return ketQua;
    }

    // Trừ hai đa thức
    cDaThuc Tru(const cDaThuc& dt) {
        int bacMax = max(iBac, dt.iBac);
        cDaThuc ketQua(bacMax);
        for (int i = 0; i <= bacMax; i++) {
            float h1 = (i <= iBac) ? fHeSo[i] : 0;
            float h2 = (i <= dt.iBac) ? dt.fHeSo[i] : 0;
            ketQua.fHeSo[i] = h1 - h2;
        }
        return ketQua;
    }
};

// =========================================================
// CHƯƠNG TRÌNH CHÍNH (MAIN)
// =========================================================
int main() {
    cDaThuc dt1, dt2;

    cout << "--- Nhap da thuc thu nhat ---\n";
    dt1.Nhap();
    cout << "Da thuc 1: "; dt1.Xuat();

    cout << "\n--- Nhap da thuc thu hai ---\n";
    dt2.Nhap();
    cout << "Da thuc 2: "; dt2.Xuat();

    // Tính giá trị tại x
    float x;
    cout << "\nNhap gia tri x de tinh P(x) cho da thuc 1: ";
    cin >> x;
    cout << "Gia tri P(" << x << ") = " << dt1.TinhGiaTri(x) << endl;

    // Phép toán cộng trừ
    cDaThuc tong = dt1.Cong(dt2);
    cout << "\nTong hai da thuc: ";
    tong.Xuat();

    cDaThuc hieu = dt1.Tru(dt2);
    cout << "Hieu hai da thuc: ";
    hieu.Xuat();
    system("pause");
    return 0;
}
