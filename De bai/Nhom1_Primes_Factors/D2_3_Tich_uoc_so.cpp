/*
============================================================
DẠNG 2.3 - TÍNH TÍCH ƯỚC SỐ μ(n)
============================================================
ĐỀ BÀI: Cho số n. Tính tích tất cả ước số của n.

CÔNG THỨC: Tích ước số = n^(τ(n)/2)
  Trong đó τ(n) là số lượng ước số.

Giải thích: Các ước có thể ghép thành cặp (d, n/d) với d*n/d = n.
  Có τ(n)/2 cặp như vậy → tích = n^(τ(n)/2).

Ví dụ: n=12, τ(12)=6 → tích ước = 12^(6/2) = 12^3 = 1728
  Kiểm tra: 1*2*3*4*6*12 = 1728 ✓
============================================================
*/
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm phân tích thừa số nguyên tố, lấy danh sách số mũ
void phanTichLayMu(int n, vector<int>& danhSachMu) {
    for (int x = 2; x * x <= n; x++) {
        if (n % x == 0) {
            int e = 0;
            while (n % x == 0) { n /= x; e++; }
            danhSachMu.push_back(e);
        }
    }
    if (n > 1) danhSachMu.push_back(1);
}

// Hàm tính số lượng ước τ(n) = (e1+1)*(e2+1)*...*(ek+1)
int tinhSoLuongUoc(const vector<int>& danhSachMu) {
    int tau = 1;
    for (int e : danhSachMu) tau *= (e + 1);
    return tau;
}

// Hàm tính tích ước theo công thức n^(τ/2)
// Lưu ý: kết quả có thể rất lớn, dùng double để ước lượng
// hoặc tính trực tiếp cho n nhỏ
double tinhTichUocCongThuc(int n, int tau) {
    return pow((double)n, (double)tau / 2.0);
}

// Hàm tính tích ước trực tiếp (chỉ dùng được với n nhỏ, tránh tràn)
long long tinhTichUocTrucTiep(int n) {
    long long tich = 1;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            tich *= i;
            if (i != n / i) tich *= (n / i);
        }
    }
    return tich;
}

int main() {
    int n;
    cout << "Nhap n: "; cin >> n;

    vector<int> danhSachMu;
    phanTichLayMu(n, danhSachMu);
    int tau = tinhSoLuongUoc(danhSachMu);

    cout << "So luong uoc tau(" << n << ") = " << tau << endl;
    cout << "Cach 1 (cong thuc n^(tau/2)): Tich uoc = "
         << n << "^(" << tau << "/2) = "
         << (long long)tinhTichUocCongThuc(n, tau) << endl;

    long long tichTrucTiep = tinhTichUocTrucTiep(n);
    cout << "Cach 2 (truc tiep):           Tich uoc = " << tichTrucTiep << endl;
    return 0;
}
/* VÍ DỤ:
   n=12: tau=6 → tich=12^3=1728   (1*2*3*4*6*12=1728 ✓)
   n=6 : tau=4 → tich=6^2=36      (1*2*3*6=36 ✓)
   n=7 : tau=2 → tich=7^1=7       (1*7=7 ✓)
*/
