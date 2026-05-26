/*
============================================================
DẠNG 9.1 - NGHỊCH ĐẢO MODULO DÙNG ĐỊNH LÝ EULER
============================================================
ĐỀ BÀI: Cho a và m với gcd(a, m) = 1. Tìm nghịch đảo modulo
của a theo mod m, tức là tìm x sao cho: a * x ≡ 1 (mod m)
Ký hiệu: x = a^(-1) mod m

CÔNG THỨC (Dùng Định lý Euler):
  Vì a^φ(m) ≡ 1 (mod m)
  → a * a^(φ(m)-1) ≡ 1 (mod m)
  → a^(-1) = a^(φ(m)-1) mod m

Điều kiện bắt buộc: gcd(a, m) = 1

Ứng dụng:
  - Tính C(n,k) mod p: dùng k!^(-1) mod p
  - Giải phương trình đồng dư ax ≡ b (mod m)
  - Mật mã học RSA
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính UCLN
long long tinhUCLN(long long a, long long b) {
    return b == 0 ? a : tinhUCLN(b, a % b);
}

// Hàm tính phi hàm Euler φ(m)
long long tinhPhiEuler(long long m) {
    long long phi = m, tam = m;
    for (long long p = 2; p * p <= tam; p++) {
        if (tam % p == 0) {
            phi -= phi / p;
            while (tam % p == 0) tam /= p;
        }
    }
    if (tam > 1) phi -= phi / tam;
    return phi;
}

// Hàm tính lũy thừa modular nhanh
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

// Hàm tìm nghịch đảo modulo dùng Định lý Euler
// Tham số:
//   a - số cần tìm nghịch đảo
//   m - modulo
// Trả về : a^(-1) mod m = a^(φ(m)-1) mod m
//          hoặc -1 nếu không tồn tại (gcd(a,m) != 1)
long long nghichDaoModEuler(long long a, long long m) {
    // Kiểm tra điều kiện tồn tại nghịch đảo
    if (tinhUCLN(a, m) != 1) return -1; // Không tồn tại

    long long phiM = tinhPhiEuler(m);
    cout << "[Euler] phi(" << m << ") = " << phiM << endl;
    cout << "[Euler] a^(-1) = a^(phi(m)-1) = " << a << "^" << (phiM-1)
         << " mod " << m << endl;

    // a^(-1) = a^(φ(m)-1) mod m
    return luyThuaMod(a, phiM - 1, m);
}

int main() {
    long long a, m;
    cout << "Tim nghich dao modulo: a * x ≡ 1 (mod m)" << endl;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap m: "; cin >> m;

    long long nghichDao = nghichDaoModEuler(a, m);

    if (nghichDao == -1) {
        cout << "Khong ton tai nghich dao vi gcd(" << a << ", " << m
             << ") = " << tinhUCLN(a, m) << " != 1" << endl;
    } else {
        cout << "\nNghich dao cua " << a << " theo mod " << m << " la: " << nghichDao << endl;
        // Kiểm tra: a * nghichDao ≡ 1 (mod m)
        long long kiemTra = (a % m * nghichDao % m) % m;
        cout << "Kiem tra: " << a << " * " << nghichDao << " mod " << m
             << " = " << kiemTra << (kiemTra == 1 ? " ≡ 1 ✓" : " ✗") << endl;
    }
    return 0;
}
/* VÍ DỤ:
   a=3, m=7:  phi(7)=6 → 3^5 mod 7 = 243 mod 7 = 5
   Kiểm tra: 3*5=15 mod 7=1 ✓

   a=4, m=6:  gcd(4,6)=2≠1 → không tồn tại
*/
