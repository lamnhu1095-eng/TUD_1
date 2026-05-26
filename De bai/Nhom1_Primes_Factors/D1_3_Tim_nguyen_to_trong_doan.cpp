/*
============================================================
DẠNG 1.3 - TÌM CÁC SỐ NGUYÊN TỐ TRONG ĐOẠN [A, B]
============================================================
ĐỀ BÀI: Cho hai số nguyên dương a và b (a <= b).
Hãy liệt kê tất cả số nguyên tố trong đoạn [a, b].
In ra tổng và đếm số lượng các số nguyên tố đó.

Ví dụ:
  Input: a = 10, b = 30
  Output: 11 13 17 19 23 29
          So luong: 6, Tong: 112

HƯỚNG DẪN:
- Với mỗi số x trong [a, b], kiểm tra x có phải số nguyên tố không
- Nếu có, đưa vào danh sách và cộng vào tổng
============================================================
*/

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm kiểm tra số nguyên tố
// Tham số: n - số cần kiểm tra
// Trả về : true nếu n là số nguyên tố
bool kiemTraNguyenTo(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Hàm tìm tất cả số nguyên tố trong đoạn [a, b]
// Tham số:
//   a, b  - giới hạn đoạn cần tìm
// Trả về : vector chứa tất cả số nguyên tố trong [a, b]
vector<int> timNguyenToDoan(int a, int b) {
    vector<int> ketQua;
    // Duyệt từng số trong đoạn [a, b]
    for (int x = a; x <= b; x++) {
        if (kiemTraNguyenTo(x)) {
            ketQua.push_back(x);
        }
    }
    return ketQua;
}

// Hàm tính tổng các phần tử trong vector
// Tham số: danhSach - vector chứa các số nguyên tố
// Trả về : tổng tất cả phần tử (dùng long long tránh tràn số)
long long tinhTong(const vector<int>& danhSach) {
    long long tong = 0;
    for (int x : danhSach) tong += x;
    return tong;
}

// Hàm in danh sách số nguyên tố và thống kê
// Tham số:
//   a, b     - giới hạn đoạn
//   danhSach - danh sách số nguyên tố đã tìm được
void inKetQua(int a, int b, const vector<int>& danhSach) {
    cout << "Cac so nguyen to trong [" << a << ", " << b << "]: ";
    if (danhSach.empty()) {
        cout << "Khong co so nguyen to nao!" << endl;
    } else {
        for (int x : danhSach) cout << x << " ";
        cout << endl;
        cout << "So luong: " << danhSach.size() << endl;
        cout << "Tong    : " << tinhTong(danhSach) << endl;
    }
}

int main() {
    int a, b;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap b: "; cin >> b;

    if (a > b) {
        cout << "Loi: a phai <= b!" << endl;
        return 1;
    }

    vector<int> danhSach = timNguyenToDoan(a, b);
    inKetQua(a, b, danhSach);

    return 0;
}

/*
THỬ VÍ DỤ:
  Input : a=10, b=30
  Output: 11 13 17 19 23 29 | So luong: 6 | Tong: 112

  Input : a=1, b=10
  Output: 2 3 5 7 | So luong: 4 | Tong: 17

  Input : a=14, b=16
  Output: Khong co so nguyen to nao!
*/
