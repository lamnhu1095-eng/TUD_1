/*
============================================================
DẠNG 4.1 - THUẬT TOÁN EUCLID: TÌM UCLN CỦA HAI SỐ
============================================================
ĐỀ BÀI: Cho hai số nguyên dương a và b. Tính UCLN(a, b)
(Ước Chung Lớn Nhất - GCD: Greatest Common Divisor).

ĐỊNH NGHĨA: UCLN(a,b) là số lớn nhất chia hết cho cả a và b.

THUẬT TOÁN EUCLID:
  ucln(a, b) = ucln(b, a mod b)  (đệ quy)
  Trường hợp dừng: ucln(a, 0) = a

Bằng chứng: Nếu d | a và d | b, thì d | (a mod b) vì a mod b = a - k*b
=> UCLN(a,b) = UCLN(b, a mod b)

Độ phức tạp: O(log(min(a,b)))
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính UCLN bằng thuật toán Euclid (đệ quy)
// Tham số: a, b - hai số cần tính UCLN
// Trả về : UCLN(a, b)
// Cách nhớ: "UCLN(a,b) = UCLN(b, số dư của a chia b)"
int tinhUCLN(int a, int b) {
    if (b == 0) return a; // Trường hợp cơ sở: UCLN(a, 0) = a
    return tinhUCLN(b, a % b); // Đệ quy: thay (a,b) bằng (b, a mod b)
}

// Hàm tính UCLN bằng vòng lặp (không đệ quy - tránh stack overflow)
// Tham số: a, b - hai số cần tính UCLN
// Trả về : UCLN(a, b)
int tinhUCLNVongLap(int a, int b) {
    while (b != 0) {
        int duTam = a % b; // Tính số dư
        a = b;             // Chuyển b sang vị trí a
        b = duTam;         // Chuyển số dư sang vị trí b
    }
    return a; // Khi b=0, a chính là UCLN
}

// Hàm trực quan hóa từng bước của thuật toán Euclid
void minhHoaEuclid(int a, int b) {
    cout << "Minh hoa tung buoc:" << endl;
    int buoc = 1;
    while (b != 0) {
        int du = a % b;
        cout << "  Buoc " << buoc++ << ": UCLN(" << a << ", " << b
             << ") = UCLN(" << b << ", " << a << " mod " << b
             << " = " << du << ")" << endl;
        a = b; b = du;
    }
    cout << "  => UCLN = " << a << endl;
}

int main() {
    int a, b;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap b: "; cin >> b;

    cout << "\nCach 1 (de quy) : UCLN(" << a << ", " << b << ") = " << tinhUCLN(a, b) << endl;
    cout << "Cach 2 (vong lap): UCLN(" << a << ", " << b << ") = " << tinhUCLNVongLap(a, b) << endl;

    cout << endl;
    minhHoaEuclid(a, b);
    return 0;
}
/* VÍ DỤ:
   a=48, b=18:
     UCLN(48,18) → UCLN(18,12) → UCLN(12,6) → UCLN(6,0) = 6
   a=100, b=75 → UCLN=25
   a=7,   b=13 → UCLN=1 (nguyên tố cùng nhau)
*/
