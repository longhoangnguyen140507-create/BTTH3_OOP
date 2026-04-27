#include "cNhanVienSX.h"
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cout << "Nhap so luong nhan vien: ";
    cin >> n;

    cNhanVienSX* ds = new cNhanVienSX[n];

    // 1. Nhập danh sách
    for (int i = 0; i < n; i++) {
        cout << "\nNhap thong tin nhan vien thu " << i + 1 << ":\n";
        ds[i].Nhap();
    }

    // 2. Xuất danh sách
    cout << "\nDANH SACH NHAN VIEN SAN XUAT:\n";
    cout << left << setw(10) << "Ma NV" << setw(20) << "Ho Ten" << setw(15) << "Ngay Sinh" 
         << setw(10) << "So SP" << setw(12) << "Don Gia" << setw(12) << "Luong" << endl;
    for (int i = 0; i < n; i++) ds[i].Xuat();

    // 3. Tính tổng lương
    float tongLuong = 0;
    for (int i = 0; i < n; i++) tongLuong += ds[i].GetLuong();
    cout << "\nTong luong cong ty phai tra: " << fixed << setprecision(0) << tongLuong << endl;

    // 4. Tìm nhân viên lương thấp nhất và tuổi cao nhất
    cNhanVienSX* nvLuongThapNhat = &ds[0];
    cNhanVienSX* nvTuoiCaoNhat = &ds[0];

    for (int i = 1; i < n; i++) {
        if (ds[i].GetLuong() < nvLuongThapNhat->GetLuong()) nvLuongThapNhat = &ds[i];
        if (ds[i].GetTuoi() > nvTuoiCaoNhat->GetTuoi()) nvTuoiCaoNhat = &ds[i];
    }

    cout << "Nhan vien co luong thap nhat: " << nvLuongThapNhat->GetHoTen() << endl;
    cout << "Nhan vien co tuoi cao nhat: " << nvTuoiCaoNhat->GetHoTen() << endl;

    // 5. Sắp xếp danh sách tăng dần theo lương
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].GetLuong() > ds[j].GetLuong()) swap(ds[i], ds[j]);
        }
    }

    cout << "\nDanh sach sau khi sap xep tang dan theo luong:\n";
    for (int i = 0; i < n; i++) ds[i].Xuat();

    delete[] ds;
    return 0;
}