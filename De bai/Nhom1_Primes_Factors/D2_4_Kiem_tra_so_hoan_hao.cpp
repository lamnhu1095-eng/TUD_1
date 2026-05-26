/*
============================================================
DẠNG 2.4 - KIỂM TRA SỐ HOÀN HẢO (PERFECT NUMBER)
============================================================
ĐỀ BÀI: Cho số n. Kiểm tra n có phải số hoàn hảo không.

ĐỊNH NGHĨA: Số hoàn hảo là số bằng tổng các ước thật sự của nó
  (các ước khác chính nó).
  Tương đương: σ(n) = 2n   (tổng ĐẦY ĐỦ gồm cả n = 2*n)

Ví dụ:
  n=6:  ước thật = {1,2,3} → 1+2+3=6 → HOÀN HẢO ✓
  n=28: ước thật = {1,2,4,7,14} → 1+2+4+7+14=28 → HOÀN HẢO ✓
  n=12: ước thật = {1,2,3,4,6} → 1+2+3+4+6=16 ≠ 12 → KHÔNG
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính tổng các ước THẬT SỰ của n (không kể n)
// Tham số: n - số cần kiểm tra
// Trả về : tổng ước thật sự (chưa bao gồm n)
// Ý tưởng: duyệt i từ 1 đến sqrt(n), thu thập cặp ước (i, n/i)
long long tinhTongUocThatSu(int n) {
    if (n <= 1) return 0;
    long long tong = 1; // Luôn có ước 1
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            tong += i;              // Ước nhỏ i
            if (i != n / i) tong += n / i; // Ước lớn n/i (nếu khác i)
        }
    }
    return tong;
}

// Hàm kiểm tra số hoàn hảo
// Tham số: n - số cần kiểm tra
// Trả về : true nếu n là số hoàn hảo
bool kiemTraSoHoanHao(int n) {
    if (n <= 1) return false;
    return tinhTongUocThatSu(n) == n;
}

// Hàm phân loại số: hoàn hảo / dư thừa / thiếu hụt
// abundant: tổng ước thật > n  (ví dụ: 12)
// deficient: tổng ước thật < n (ví dụ: 7)
// perfect  : tổng ước thật = n (ví dụ: 6)
void phanLoaiSo(int n) {
    long long tongUoc = tinhTongUocThatSu(n);
    cout << "Tong uoc that su cua " << n << " = " << tongUoc << endl;
    if (tongUoc == n) cout << "=> " << n << " la SO HOAN HAO (Perfect)" << endl;
    else if (tongUoc > n) cout << "=> " << n << " la so DU THUA (Abundant)" << endl;
    else cout << "=> " << n << " la so THIEU HUT (Deficient)" << endl;
}

int main() {
    int n;
    cout << "Nhap n: "; cin >> n;
    phanLoaiSo(n);
    return 0;
}
/* VÍ DỤ:
   n=6  → Tong=6  → SO HOAN HAO
   n=28 → Tong=28 → SO HOAN HAO
   n=12 → Tong=16 → so DU THUA
   n=7  → Tong=1  → so THIEU HUT
*/
