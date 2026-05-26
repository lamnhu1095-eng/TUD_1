/*
============================================================
DẠNG 2.2 - TÍNH TỔNG ƯỚC SỐ σ(n)
============================================================
ĐỀ BÀI: Cho số n. Tính tổng tất cả ước số của n (ký hiệu σ(n)).

CÔNG THỨC: Nếu n = p1^e1 * p2^e2 * ... * pk^ek thì:
  σ(n) = Π [(p^(e+1) - 1) / (p - 1)]

Ví dụ: n=12=2^2*3 → σ(12) = (2^3-1)/(2-1) * (3^2-1)/(3-1) = 7*4 = 28
============================================================
*/
#include <iostream>
#include <vector>
using namespace std;

// Hàm tính lũy thừa nguyên
// Trả về: coSo^soMu (kiểu long long)
long long luyThua(long long coSo, int soMu) {
    long long kq = 1;
    for (int i = 0; i < soMu; i++) kq *= coSo;
    return kq;
}

// Hàm phân tích thừa số nguyên tố, lưu cả cơ số và số mũ
// Tham số n sẽ bị biến đổi trong quá trình phân tích
void phanTichThuaSo(int n, vector<int>& coSo, vector<int>& mu) {
    for (int x = 2; x * x <= n; x++) {
        if (n % x == 0) {
            int e = 0;
            while (n % x == 0) { n /= x; e++; }
            coSo.push_back(x);
            mu.push_back(e);
        }
    }
    if (n > 1) { coSo.push_back(n); mu.push_back(1); }
}

// Hàm tính tổng ước σ(n) theo công thức
// Với mỗi cặp (p, e): đóng góp = (p^(e+1) - 1) / (p - 1)
// Đây là tổng cấp số nhân: 1 + p + p^2 + ... + p^e
long long tinhTongUocSo(const vector<int>& coSo, const vector<int>& mu) {
    long long sigma = 1;
    for (int i = 0; i < (int)coSo.size(); i++) {
        long long p = coSo[i], e = mu[i];
        long long dongGop = (luyThua(p, e + 1) - 1) / (p - 1);
        sigma *= dongGop;
    }
    return sigma;
}

// Hàm tính tổng ước bằng duyệt trực tiếp (để kiểm chứng, O(sqrt(n)))
// Duyệt i từ 1 đến sqrt(n), nếu n%i==0 thì i và n/i đều là ước
long long tinhTongUocTrucTiep(int n) {
    long long tong = 0;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            tong += i;
            if (i != n / i) tong += n / i;
        }
    }
    return tong;
}

int main() {
    int n;
    cout << "Nhap n: "; cin >> n;

    vector<int> coSo, mu;
    phanTichThuaSo(n, coSo, mu);

    cout << "Phan tich: " << n << " = ";
    for (int i = 0; i < (int)coSo.size(); i++) {
        cout << coSo[i] << "^" << mu[i];
        if (i < (int)coSo.size() - 1) cout << " * ";
    }
    cout << endl;

    long long sigma = tinhTongUocSo(coSo, mu);
    cout << "Cach 1 (cong thuc): sigma(" << n << ") = " << sigma << endl;

    long long kiemChung = tinhTongUocTrucTiep(n);
    cout << "Cach 2 (truc tiep): sigma(" << n << ") = " << kiemChung << endl;
    return 0;
}
/* VÍ DỤ:
   n=12=2^2*3 → σ=28    n=6=2*3 → σ=12    n=7 → σ=8
*/
