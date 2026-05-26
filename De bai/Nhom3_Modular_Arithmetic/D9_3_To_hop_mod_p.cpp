/*
============================================================
DẠNG 9.3 - TÍNH TỔ HỢP C(n,k) MOD P
============================================================
ĐỀ BÀI: Cho n, k, p (p là số nguyên tố lớn). Tính C(n,k) mod p.

CÔNG THỨC:
  C(n,k) = n! / (k! * (n-k)!)
  C(n,k) mod p = n! * (k!)^(-1) * ((n-k)!)^(-1) mod p

  Trong đó (k!)^(-1) là nghịch đảo modulo của k! theo mod p.
  Dùng Định lý Fermat: (k!)^(-1) = (k!)^(p-2) mod p

ĐIỀU KIỆN: p phải là số nguyên tố và n, k < p

Ứng dụng: Bài toán đếm tổ hợp trong không gian số rất lớn,
  ví dụ: đường đi trên lưới, số cách chọn nhóm, Pascal's triangle mod p
============================================================
*/
#include <iostream>
#include <vector>
using namespace std;

// Hàm tính lũy thừa modular nhanh O(log n)
// Tính coSo^soMu mod mod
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

// Hàm tìm nghịch đảo modulo theo Fermat: a^(-1) = a^(p-2) mod p
// Yêu cầu: p là số nguyên tố
long long nghichDaoMod(long long a, long long p) {
    return luyThuaMod(a, p - 2, p);
}

// Hàm tính giai thừa n! mod p
// Tham số: n - số cần tính giai thừa, p - modulo
// Trả về : n! mod p
long long giaiThuaMod(int n, long long p) {
    long long kq = 1;
    for (int i = 2; i <= n; i++) {
        kq = kq * i % p; // Nhân và lấy mod sau mỗi bước để tránh tràn
    }
    return kq;
}

// Hàm tính C(n, k) mod p
// Tham số: n, k - chỉ số tổ hợp; p - số nguyên tố (modulo)
// Trả về : C(n,k) mod p
// Công thức: C(n,k) = n! * (k!)^(-1) * ((n-k)!)^(-1) mod p
long long toHopMod(int n, int k, long long p) {
    if (k < 0 || k > n) return 0; // Điều kiện biên
    if (k == 0 || k == n) return 1;

    // Tính n! mod p
    long long tuSo = giaiThuaMod(n, p);
    cout << "[C(n,k)] " << n << "! mod " << p << " = " << tuSo << endl;

    // Tính k! mod p và nghịch đảo của nó
    long long giaiThuaK = giaiThuaMod(k, p);
    long long nghichDaoK = nghichDaoMod(giaiThuaK, p);
    cout << "[C(n,k)] " << k << "! mod " << p << " = " << giaiThuaK
         << ", nghich dao = " << nghichDaoK << endl;

    // Tính (n-k)! mod p và nghịch đảo của nó
    long long giaiThuaNK = giaiThuaMod(n - k, p);
    long long nghichDaoNK = nghichDaoMod(giaiThuaNK, p);
    cout << "[C(n,k)] (" << n << "-" << k << ")! mod " << p << " = " << giaiThuaNK
         << ", nghich dao = " << nghichDaoNK << endl;

    // C(n,k) = n! * (k!)^(-1) * ((n-k)!)^(-1) mod p
    long long ketQua = tuSo % p * nghichDaoK % p * nghichDaoNK % p;
    return ketQua;
}

// Hàm tính C(n,k) trực tiếp bằng Pascal's Triangle (chỉ dùng n nhỏ, không mod)
// Dùng để kiểm chứng với n nhỏ
long long toHopTrucTiep(int n, int k) {
    if (k < 0 || k > n) return 0;
    if (k == 0 || k == n) return 1;
    // Dùng tam giác Pascal: C(n,k) = C(n-1,k-1) + C(n-1,k)
    vector<vector<long long> > C(n + 1, vector<long long>(k + 1, 0));
    for (int i = 0; i <= n; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= min(i, k); j++) {
            C[i][j] = C[i-1][j-1] + C[i-1][j];
        }
    }
    return C[n][k];
}

int main() {
    int n, k;
    long long p;
    cout << "Tinh C(n, k) mod p (p la so nguyen to)" << endl;
    cout << "Nhap n: "; cin >> n;
    cout << "Nhap k: "; cin >> k;
    cout << "Nhap p: "; cin >> p;

    long long ketQua = toHopMod(n, k, p);
    cout << "\nC(" << n << ", " << k << ") mod " << p << " = " << ketQua << endl;

    // Kiểm chứng với n nhỏ
    if (n <= 20) {
        long long trucTiep = toHopTrucTiep(n, k) % p;
        cout << "Kiem chung (Pascal truc tiep) = " << trucTiep << endl;
        cout << (ketQua == trucTiep ? "=> DUNG ✓" : "=> SAI ✗") << endl;
    }
    return 0;
}
/* VÍ DỤ:
   C(5,2) mod 7 = 10 mod 7 = 3
   C(10,3) mod 13 = 120 mod 13 = 3
   C(100,50) mod 1000000007 = ? (số lớn, chỉ dùng cách modular)
*/
