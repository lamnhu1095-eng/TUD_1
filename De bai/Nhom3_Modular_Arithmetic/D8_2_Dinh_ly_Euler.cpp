/*
============================================================
DẠNG 8.2 - ĐỊNH LÝ EULER: RÚT GỌN SỐ MŨ LỚN (TỔNG QUÁT)
============================================================
ĐỀ BÀI: Cho a, n, m (không yêu cầu m nguyên tố).
Tính a^n mod m dùng Định lý Euler (tổng quát hơn Fermat).

ĐỊNH LÝ EULER:
  Nếu gcd(a, m) = 1 thì: a^φ(m) ≡ 1 (mod m)
  Trong đó φ(m) là phi hàm Euler.

ĐỊNH LÝ FERMAT LÀ TRƯỜNG HỢP RIÊNG:
  Khi m = p (số nguyên tố): φ(p) = p-1
  → a^(p-1) ≡ 1 (mod p)  (chính là Fermat)

ỨNG DỤNG RÚT GỌN SỐ MŨ:
  a^n ≡ a^(n mod φ(m))  (mod m)  khi gcd(a,m)=1

Ví dụ: Tính 3^1000 mod 10
  φ(10) = φ(2*5) = 4
  gcd(3,10) = 1 ✓
  1000 mod 4 = 0 → 3^0 = 1? Không!
  Chú ý: khi n mod φ(m) = 0 → dùng φ(m) thay vì 0
  → 3^4 mod 10 = 81 mod 10 = 1 ✓
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính UCLN
long long tinhUCLN(long long a, long long b) {
    return b == 0 ? a : tinhUCLN(b, a % b);
}

// Hàm tính phi hàm Euler φ(n)
// Áp dụng công thức: phi = n * Π(1 - 1/p) với p là ước nguyên tố của n
long long tinhPhiEuler(long long n) {
    long long phi = n, tam = n;
    for (long long p = 2; p * p <= tam; p++) {
        if (tam % p == 0) {
            phi -= phi / p;
            while (tam % p == 0) tam /= p;
        }
    }
    if (tam > 1) phi -= phi / tam;
    return phi;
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

// Hàm tính a^n mod m dùng Định lý Euler
// Tham số:
//   a - cơ số
//   n - số mũ (có thể rất lớn, kiểu long long)
//   m - modulo (không cần là số nguyên tố)
// Trả về : a^n mod m
// Điều kiện áp dụng: gcd(a, m) = 1
long long luyThuaModEuler(long long a, long long n, long long m) {
    // Kiểm tra điều kiện: gcd(a,m) phải = 1
    if (tinhUCLN(a, m) != 1) {
        cout << "[Canh bao] gcd(a,m) != 1, khong ap dung duoc Dinh ly Euler!" << endl;
        cout << "           Dung binary exponentiation thong thuong." << endl;
        return luyThuaMod(a, n, m);
    }

    // Tính phi(m)
    long long phiM = tinhPhiEuler(m);
    cout << "[Euler] phi(" << m << ") = " << phiM << endl;

    // Rút gọn số mũ: n mod phi(m)
    long long soMuRutGon = n % phiM;
    // Chú ý: nếu soMuRutGon = 0 và n >= phiM, dùng phiM (không dùng 0)
    if (soMuRutGon == 0 && n >= phiM) soMuRutGon = phiM;

    cout << "[Euler] n = " << n << " mod phi(" << m << ") = "
         << n << " mod " << phiM << " = " << soMuRutGon << endl;

    return luyThuaMod(a, soMuRutGon, m);
}

int main() {
    long long a, n, m;
    cout << "Tinh a^n mod m (dung Dinh ly Euler)" << endl;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap n: "; cin >> n;
    cout << "Nhap m: "; cin >> m;

    long long ketQua = luyThuaModEuler(a, n, m);
    cout << "\n" << a << "^" << n << " mod " << m << " = " << ketQua << endl;

    // Kiểm chứng với binary exp trực tiếp
    long long kiemChung = luyThuaMod(a, n, m);
    cout << "Kiem chung (binary exp truc tiep) = " << kiemChung << endl;
    cout << (ketQua == kiemChung ? "=> DUNG ✓" : "=> SAI ✗") << endl;

    return 0;
}
/* VÍ DỤ:
   a=3, n=1000, m=10:
     phi(10)=4, gcd(3,10)=1 ✓
     1000 mod 4 = 0 → dung phiM=4 → 3^4=81 mod 10 = 1
   a=2, n=100, m=15:
     phi(15)=phi(3*5)=(3-1)*(5-1)=8
     100 mod 8 = 4 → 2^4=16 mod 15 = 1
*/
