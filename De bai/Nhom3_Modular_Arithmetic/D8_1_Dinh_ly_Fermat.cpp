/*
============================================================
DẠNG 8.1 - ĐỊNH LÝ FERMAT NHỎ: RÚT GỌN SỐ MŨ LỚN
============================================================
ĐỀ BÀI: Cho a, n, p (p là số nguyên tố, gcd(a,p)=1).
Tính a^n mod p sử dụng Định lý Fermat nhỏ để rút gọn số mũ.

ĐỊNH LÝ FERMAT NHỎ:
  Nếu p là số nguyên tố và gcd(a, p) = 1, thì:
  a^(p-1) ≡ 1 (mod p)

ỨNG DỤNG RÚT GỌN SỐ MŨ:
  a^n ≡ a^(n mod (p-1))  (mod p)
  
  Vì a^(p-1) ≡ 1, nên a^(k*(p-1)) ≡ 1^k = 1
  → a^n = a^(q*(p-1) + r) = (a^(p-1))^q * a^r ≡ 1 * a^r = a^r
  Trong đó r = n mod (p-1)

Ví dụ: Tính 3^100 mod 7
  p=7 → p-1=6 → 100 mod 6 = 4
  → 3^100 ≡ 3^4 = 81 ≡ 4 (mod 7)
  
Keyword "kiến trúc" slide: Định lý Fermat dùng trong RSA,
  kiến trúc mật mã học hiện đại.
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
// Đây là hàm cốt lõi, được dùng sau khi đã rút gọn số mũ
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

// Hàm tính a^n mod p dùng Định lý Fermat nhỏ
// Tham số:
//   a - cơ số
//   n - số mũ (có thể rất lớn)
//   p - số nguyên tố (modulo)
// Trả về : a^n mod p
// Bước 1: Kiểm tra điều kiện định lý (p nguyên tố, gcd(a,p)=1)
// Bước 2: Rút gọn số mũ: n_rutgon = n mod (p-1)
// Bước 3: Tính a^n_rutgon mod p
long long luyThuaModFermat(long long a, long long n, long long p) {
    // Điều kiện: p phải là số nguyên tố
    if (!kiemTraNguyenTo(p)) {
        // Nếu p không nguyên tố thì không áp dụng Fermat được
        // Dùng binary exponentiation thông thường
        return luyThuaMod(a, n, p);
    }
    // Nếu a chia hết cho p thì a^n ≡ 0 (mod p)
    if (a % p == 0) return 0;

    // Rút gọn số mũ: thay n bằng n mod (p-1)
    long long soMuRutGon = n % (p - 1);
    cout << "[Fermat] n = " << n << ", p-1 = " << (p-1)
         << " => so mu rut gon = " << n << " mod " << (p-1)
         << " = " << soMuRutGon << endl;

    return luyThuaMod(a, soMuRutGon, p);
}

int main() {
    long long a, n, p;
    cout << "Tinh a^n mod p (p phai la so nguyen to)" << endl;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap n: "; cin >> n;
    cout << "Nhap p: "; cin >> p;

    if (!kiemTraNguyenTo(p)) {
        cout << "Canh bao: " << p << " khong phai so nguyen to!" << endl;
        cout << "Ket qua (binary exp): " << luyThuaMod(a, n, p) << endl;
        return 0;
    }

    long long ketQua = luyThuaModFermat(a, n, p);
    cout << a << "^" << n << " mod " << p << " = " << ketQua << endl;

    // Kiểm chứng với binary exp trực tiếp (nếu n không quá lớn)
    long long kiemChung = luyThuaMod(a, n, p);
    cout << "Kiem chung (binary exp truc tiep): " << kiemChung << endl;
    cout << (ketQua == kiemChung ? "=> DUNG ✓" : "=> SAI ✗") << endl;

    return 0;
}
/* VÍ DỤ:
   a=3, n=100, p=7:  100 mod 6=4 → 3^4=81 mod 7=4
   a=2, n=1000, p=13: 1000 mod 12=4 → 2^4=16 mod 13=3
*/
