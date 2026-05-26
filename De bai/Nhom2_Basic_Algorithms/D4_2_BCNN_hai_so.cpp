/*
============================================================
DẠNG 4.2 - BCNN CỦA HAI SỐ VÀ KIỂM TRA NGUYÊN TỐ CÙNG NHAU
============================================================
ĐỀ BÀI: Cho hai số a, b. Tính BCNN(a, b) và kiểm tra
xem a, b có nguyên tố cùng nhau không.

CÔNG THỨC:
  BCNN(a, b) = (a * b) / UCLN(a, b)

ĐỊNH NGHĨA:
  a, b nguyên tố cùng nhau ⟺ UCLN(a, b) = 1

Lưu ý: Tính a*b trước rồi mới chia (có thể tràn số với số lớn)
  → An toàn hơn: BCNN = (a / UCLN) * b  (chia trước, nhân sau)
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính UCLN (Ước Chung Lớn Nhất)
int tinhUCLN(int a, int b) {
    return b == 0 ? a : tinhUCLN(b, a % b);
}

// Hàm tính BCNN (Bội Chung Nhỏ Nhất)
// Tham số: a, b - hai số nguyên dương
// Trả về : BCNN(a, b) = (a / UCLN) * b
// Lý do chia trước: tránh tràn số (a*b có thể quá lớn với int)
long long tinhBCNN(int a, int b) {
    int ucln = tinhUCLN(a, b);
    return (long long)(a / ucln) * b; // Chia a cho ucln trước rồi nhân b
}

// Hàm kiểm tra hai số có nguyên tố cùng nhau không
// Tham số: a, b - hai số cần kiểm tra
// Trả về : true nếu UCLN(a,b) = 1 (nguyên tố cùng nhau)
bool nguyenToCungNhau(int a, int b) {
    return tinhUCLN(a, b) == 1;
}

int main() {
    int a, b;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap b: "; cin >> b;

    int ucln = tinhUCLN(a, b);
    long long bcnn = tinhBCNN(a, b);

    cout << "\nUCLN(" << a << ", " << b << ") = " << ucln << endl;
    cout << "BCNN(" << a << ", " << b << ") = " << bcnn << endl;
    cout << "Kiem tra: UCLN * BCNN = " << ucln << " * " << bcnn
         << " = " << (long long)ucln * bcnn
         << (ucln * bcnn == (long long)a * b ? " = a*b ✓" : " ≠ a*b ?") << endl;

    if (nguyenToCungNhau(a, b))
        cout << "\n" << a << " va " << b << " LA nguyen to cung nhau (UCLN=1)" << endl;
    else
        cout << "\n" << a << " va " << b << " KHONG nguyen to cung nhau (UCLN=" << ucln << ")" << endl;

    return 0;
}
/* VÍ DỤ:
   a=12, b=18 → UCLN=6, BCNN=36
   a=4,  b=6  → UCLN=2, BCNN=12
   a=7,  b=13 → UCLN=1, BCNN=91, nguyên tố cùng nhau
*/
