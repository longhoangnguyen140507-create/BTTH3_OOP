#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>

using namespace std;

// =========================================================
// ĐỊNH NGHĨA LỚP cArray
// =========================================================
class cArray {
private:
    int iSize;      // Thuộc tính lưu số lượng phần tử
    int* iArr;      // Thuộc tính con trỏ quản lý mảng động

    // Hàm bổ trợ nội bộ kiểm tra số nguyên tố
    bool KiemTraNguyenTo(int n) {
        if (n < 2) return false;
        for (int i = 2; i <= sqrt(n); i++) {
            if (n % i == 0) return false;
        }
        return true;
    }

public:
    // Hàm thiết lập (Constructor)
    cArray() {
        iSize = 0;
        iArr = nullptr;
    }

    // Hàm hủy (Destructor) để giải phóng bộ nhớ
    ~cArray() {
        if (iArr != nullptr) {
            delete[] iArr;
        }
    }

    // Tạo mảng ngẫu nhiên n phần tử
    void TaoMangNgauNhien(int n) {
        if (iArr != nullptr) delete[] iArr; // Xóa mảng cũ nếu có
        iSize = n;
        iArr = new int[iSize];
        srand(time(NULL));
        for (int i = 0; i < iSize; i++) {
            iArr[i] = rand() % 100; // Giá trị từ 0 đến 99
        }
    }

    // Xuất các phần tử trong mảng
    void Xuat() {
        for (int i = 0; i < iSize; i++) {
            cout << iArr[i] << " ";
        }
        cout << endl;
    }

    // Đếm số lần xuất hiện của giá trị x
    int DemGiaTriX(int x) {
        int count = 0;
        for (int i = 0; i < iSize; i++) {
            if (iArr[i] == x) count++;
        }
        return count;
    }

    // Kiểm tra mảng có tăng dần hay không
    bool KiemTraTangDan() {
        if (iSize <= 1) return true;
        for (int i = 0; i < iSize - 1; i++) {
            if (iArr[i] > iArr[i + 1]) return false;
        }
        return true;
    }

    // Tìm phần tử lẻ nhỏ nhất
    int TimLeNhoNhat() {
        int minLe = -1;
        for (int i = 0; i < iSize; i++) {
            if (iArr[i] % 2 != 0) {
                if (minLe == -1 || iArr[i] < minLe) {
                    minLe = iArr[i];
                }
            }
        }
        return minLe;
    }

    // Tìm số nguyên tố lớn nhất
    int TimNguyenToLonNhat() {
        int maxNT = -1;
        for (int i = 0; i < iSize; i++) {
            if (KiemTraNguyenTo(iArr[i])) {
                if (maxNT == -1 || iArr[i] > maxNT) {
                    maxNT = iArr[i];
                }
            }
        }
        return maxNT;
    }

    // Sắp xếp mảng tăng dần (Interchange Sort)
    void SapXepTang() {
        for (int i = 0; i < iSize - 1; i++) {
            for (int j = i + 1; j < iSize; j++) {
                if (iArr[i] > iArr[j]) swap(iArr[i], iArr[j]);
            }
        }
    }

    // Sắp xếp mảng giảm dần
    void SapXepGiam() {
        for (int i = 0; i < iSize - 1; i++) {
            for (int j = i + 1; j < iSize; j++) {
                if (iArr[i] < iArr[j]) swap(iArr[i], iArr[j]);
            }
        }
    }
};

// =========================================================
// CHƯƠNG TRÌNH CHÍNH (MAIN)
// =========================================================
int main() {
    cArray myArr;
    int n, x;

    cout << "===== KIEM THU LOP cArray =====\n";
    cout << "Nhap so luong phan tu n: ";
    cin >> n;

    // 1. Tạo và xuất mảng
    myArr.TaoMangNgauNhien(n);
    cout << "Mang ngau nhien vua tao: ";
    myArr.Xuat();

    // 2. Đếm x
    cout << "\nNhap gia tri x can dem: ";
    cin >> x;
    cout << "Gia tri " << x << " xuat hien " << myArr.DemGiaTriX(x) << " lan." << endl;

    // 3. Kiểm tra tính chất
    if (myArr.KiemTraTangDan()) {
        cout << "Mang dang o trang thai TANG DAN." << endl;
    } else {
        cout << "Mang KHONG tang dan." << endl;
    }

    // 4. Tìm kiếm đặc biệt
    int ln = myArr.TimLeNhoNhat();
    if (ln != -1) cout << "So le nho nhat: " << ln << endl;
    else cout << "Khong co so le trong mang." << endl;

    int nt = myArr.TimNguyenToLonNhat();
    if (nt != -1) cout << "So nguyen to lon nhat: " << nt << endl;
    else cout << "Khong co so nguyen to trong mang." << endl;

    // 5. Sắp xếp
    cout << "\n--- Sap xep mang tang dan ---" << endl;
    myArr.SapXepTang();
    myArr.Xuat();

    cout << "\n--- Sap xep mang giam dan ---" << endl;
    myArr.SapXepGiam();
    myArr.Xuat();
    system("pause");
    return 0;
}