#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// =========================================================
// ĐỊNH NGHĨA LỚP cNhanVienSX
// =========================================================
class cNhanVienSX {
private:
    string sMaNV;       // Mã nhân viên
    string sHoTen;      // Họ tên
    string sNgaySinh;   // Ngày sinh
    int iSoSanPham;     // Số sản phẩm đã gia công
    float fDonGia;      // Đơn giá một sản phẩm

public:
    // Constructor mặc định
    cNhanVienSX() {
        sMaNV = sHoTen = sNgaySinh = "";
        iSoSanPham = 0;
        fDonGia = 0.0;
    }

    // Phương thức nhập thông tin
    void Nhap() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Xóa bộ nhớ đệm
        cout << "Nhap Ma NV: "; getline(cin, sMaNV);
        cout << "Nhap Ho ten: "; getline(cin, sHoTen);
        cout << "Nhap Ngay sinh (dd/mm/yyyy): "; getline(cin, sNgaySinh);
        cout << "Nhap so san pham: "; cin >> iSoSanPham;
        cout << "Nhap don gia: "; cin >> fDonGia;
    }

    // Phương thức tính lương = số sản phẩm * đơn giá
    float TinhLuong() const {
        return iSoSanPham * fDonGia;
    }

    // Phương thức xuất thông tin
    void Xuat() const {
        cout << left << setw(10) << sMaNV 
             << setw(20) << sHoTen 
             << setw(15) << sNgaySinh 
             << setw(10) << iSoSanPham 
             << setw(15) << fixed << setprecision(0) << fDonGia 
             << setw(15) << TinhLuong() << endl;
    }

    // Các hàm bổ trợ (Getter)
    float GetLuong() const { return TinhLuong(); }
    string GetHoTen() const { return sHoTen; }
    
    // Tính tuổi dựa trên 4 ký tự cuối của chuỗi ngày sinh
    int GetTuoi() const {
        if (sNgaySinh.length() >= 4) {
            int namSinh = stoi(sNgaySinh.substr(sNgaySinh.length() - 4));
            return 2026 - namSinh; // Giả định năm hiện tại là 2026
        }
        return 0;
    }
};

// =========================================================
// CHƯƠNG TRÌNH CHÍNH (MAIN)
// =========================================================
int main() {
    int n;
    cout << "===== QUAN LY NHAN VIEN SAN XUAT =====\n";
    cout << "Nhap so luong nhan vien: ";
    cin >> n;

    // Khởi tạo danh sách n nhân viên
    vector<cNhanVienSX> ds(n);

    // 1. Nhập danh sách nhân viên sản xuất
    for (int i = 0; i < n; i++) {
        cout << "\nNhap thong tin nhan vien thu " << i + 1 << ":\n";
        ds[i].Nhap();
    }

    // 2. Xuất danh sách nhân viên dưới dạng bảng
    cout << "\n" << setfill('=') << setw(85) << "" << setfill(' ') << endl;
    cout << left << setw(10) << "Ma NV" << setw(20) << "Ho Ten" << setw(15) << "Ngay Sinh" 
         << setw(10) << "So SP" << setw(15) << "Don Gia" << setw(15) << "Luong" << endl;
    cout << setfill('-') << setw(85) << "" << setfill(' ') << endl;
    for (const auto& nv : ds) nv.Xuat();
    cout << setfill('=') << setw(85) << "" << setfill(' ') << endl;

    // 3. Tính tổng lương công ty phải trả
    float tongLuong = 0;
    for (const auto& nv : ds) tongLuong += nv.GetLuong();
    cout << "\n=> Tong luong cong ty phai tra: " << fixed << setprecision(0) << tongLuong << endl;

    // 4. Tìm nhân viên lương thấp nhất và tuổi cao nhất
    if (n > 0) {
        int idxLuongThap = 0;
        int idxTuoiCao = 0;

        for (int i = 1; i < n; i++) {
            if (ds[i].GetLuong() < ds[idxLuongThap].GetLuong()) idxLuongThap = i;
            if (ds[i].GetTuoi() > ds[idxTuoiCao].GetTuoi()) idxTuoiCao = i;
        }

        cout << "=> Nhan vien co luong thap nhat: " << ds[idxLuongThap].GetHoTen() << " (" << ds[idxLuongThap].GetLuong() << ")" << endl;
        cout << "=> Nhan vien co tuoi cao nhat: " << ds[idxTuoiCao].GetHoTen() << " (" << ds[idxTuoiCao].GetTuoi() << " tuoi)" << endl;
    }

    // 5. Sắp xếp danh sách tăng dần theo lương
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ds[i].GetLuong() > ds[j].GetLuong()) {
                swap(ds[i], ds[j]);
            }
        }
    }

    cout << "\nDANH SACH SAU KHI SAP XEP TANG DAN THEO LUONG:\n";
    for (const auto& nv : ds) nv.Xuat();
    system("pause");
    return 0;
}