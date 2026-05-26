/*
============================================================
DẠNG 9.2 - NGHỊCH ĐẢO MODULO DÙNG ĐỊNH LÝ FERMAT NHỎ
============================================================
ĐỀ BÀI: Cho a và p (p phải là SỐ NGUYÊN TỐ), gcd(a,p)=1.
Tìm a^(-1) mod p.

CÔNG THỨC (Dùng Định lý Fermat nhỏ - đơn giản hơn Euler):
  Vì p là số nguyên tố → a^(p-1) ≡ 1 (mod p)  [Fermat]
  → a * a^(p-2) ≡ 1 (mod p)
  → a^(-1) = a^(p-2) mod p

So sánh với Cách Euler:
  Euler : a^(-1) = a^(φ(m)-1) mod m  (cần tính φ(m))
  Fermat: a^(-1) = a^(p-2)   mod p   (đơn giản hơn, chỉ cần p-2)

  → Trong thi cử với modulo là số nguyên tố → DÙNG FERMAT!
============================================================
*/
#include <iostream>
using namespace std;

// Hàm kiểm tra số nguyên tố
bool kiemTraNguyenTo(long long n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (long long i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

// Hàm tính UCLN
long long tinhUCLN(long long a, long long b) {
    return b == 0 ? a : tinhUCLN(b, a % b);
}

// Hàm tính lũy thừa modular nhanh O(log n)
long long luyThuaMod(long long coSo, long long soMu, long long mod) {
    long long kq = 1;
    coSo %= mod;
    while (soMu > 0) {
        if (soMu % 2 == 1) kq = kq * coSo % mod;
        soMu /= 2;
        coSo = coSo * coSo % mod;
    }
    return kq;
}

// Hàm tìm nghịch đảo modulo dùng Định lý Fermat nhỏ
// Điều kiện: p PHẢI là số nguyên tố
// Tham số:
//   a - số cần tìm nghịch đảo
//   p - modulo (bắt buộc phải là số nguyên tố)
// Trả về : a^(-1) mod p = a^(p-2) mod p
//          hoặc -1 nếu điều kiện không thỏa
long long nghichDaoModFermat(long long a, long long p) {
    // Kiểm tra p phải là số nguyên tố
    if (!kiemTraNguyenTo(p)) {
        cout << "[Loi] " << p << " khong phai so nguyen to!" << endl;
        cout << "      Hay dung Dinh ly Euler thay the." << endl;
        return -1;
    }
    // Kiểm tra gcd(a, p) = 1
    if (tinhUCLN(a, p) != 1) {
        cout << "[Loi] gcd(" << a << ", " << p << ") != 1, khong ton tai nghich dao!" << endl;
        return -1;
    }
    // Áp dụng: a^(-1) = a^(p-2) mod p
    cout << "[Fermat] a^(-1) = " << a << "^(" << p << "-2) = "
         << a << "^" << (p-2) << " mod " << p << endl;
    return luyThuaMod(a, p - 2, p);
}

int main() {
    long long a, p;
    cout << "Tim nghich dao a^(-1) mod p (p phai la so nguyen to)" << endl;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap p: "; cin >> p;

    long long nghichDao = nghichDaoModFermat(a, p);

    if (nghichDao != -1) {
        cout << "\nNghich dao cua " << a << " theo mod " << p << " la: " << nghichDao << endl;
        long long kiemTra = (a % p * nghichDao % p) % p;
        cout << "Kiem tra: " << a << " * " << nghichDao << " mod " << p
             << " = " << kiemTra << (kiemTra == 1 ? " ≡ 1 ✓" : " ✗") << endl;
    }
    return 0;
}
/* VÍ DỤ:
   a=3, p=7: 3^(-1) = 3^5 mod 7 = 243 mod 7 = 5
   Kiểm tra: 3*5=15 mod 7=1 ✓

   a=2, p=11: 2^(-1) = 2^9 mod 11 = 512 mod 11 = 6
   Kiểm tra: 2*6=12 mod 11=1 ✓
*/
