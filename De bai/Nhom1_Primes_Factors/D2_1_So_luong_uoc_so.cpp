/*
============================================================
DẠNG 2.1 - TÍNH SỐ LƯỢNG ƯỚC SỐ τ(n)
============================================================
ĐỀ BÀI: Cho số nguyên dương n. Tính số lượng ước số của n.
Ký hiệu τ(n) (tau) hoặc d(n).

Ví dụ:
  n = 12:  ước = {1,2,3,4,6,12} → τ(12) = 6
  n = 36:  36 = 2^2 * 3^2     → τ(36) = (2+1)*(2+1) = 9

CÔNG THỨC:
  Nếu n = p1^e1 * p2^e2 * ... * pk^ek
  Thì τ(n) = (e1+1) * (e2+1) * ... * (ek+1)

HƯỚNG DẪN:
- Phân tích n ra thừa số nguyên tố
- Áp dụng công thức nhân các (số_mũ + 1)
============================================================
*/

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm phân tích thừa số nguyên tố
// Tham số:
//   n           - số cần phân tích
//   danhSachMu  - vector lưu số mũ e1, e2, ... của từng thừa số
// (Không cần lưu cơ số vì công thức chỉ cần số mũ)
void phanTichLayMu(int n, vector<int>& danhSachMu) {
    // Thử chia cho từng x từ 2 đến sqrt(n)
    for (int x = 2; x * x <= n; x++) {
        if (n % x == 0) {
            int soMu = 0;
            while (n % x == 0) {
                n /= x;
                soMu++;
            }
            danhSachMu.push_back(soMu);
        }
    }
    // Nếu n > 1 thì n là thừa số nguyên tố cuối (số mũ = 1)
    if (n > 1) {
        danhSachMu.push_back(1);
    }
}

// Hàm tính số lượng ước số τ(n) theo công thức
// Tham số: danhSachMu - danh sách số mũ từ phân tích thừa số nguyên tố
// Trả về : τ(n) = (e1+1)*(e2+1)*...*(ek+1)
int tinhSoLuongUocSo(const vector<int>& danhSachMu) {
    int tauN = 1;
    for (int mu : danhSachMu) {
        tauN *= (mu + 1); // Mỗi thừa số nguyên tố p^e đóng góp (e+1) ước
    }
    return tauN;
}

// Hàm đếm ước số bằng cách duyệt trực tiếp (để kiểm tra lại)
// Tham số: n - số cần đếm ước
// Trả về : số lượng ước của n
// Lưu ý  : Cách này O(sqrt(n)), phù hợp để verify kết quả
int demUocSoTrucTiep(int n) {
    int dem = 0;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            dem += 2; // Tìm được cặp ước (i, n/i)
            if (i == n / i) dem--; // Tránh đếm đôi khi i = sqrt(n)
        }
    }
    return dem;
}

int main() {
    int n;
    cout << "Nhap so nguyen duong n: ";
    cin >> n;

    // --- Cách 1: Dùng công thức τ(n) ---
    vector<int> danhSachMu;
    phanTichLayMu(n, danhSachMu);
    int tauN = tinhSoLuongUocSo(danhSachMu);

    cout << "\nCach 1 (cong thuc phan tich thua so):" << endl;
    cout << "  tau(" << n << ") = ";
    for (int i = 0; i < (int)danhSachMu.size(); i++) {
        cout << "(" << danhSachMu[i] << "+1)";
        if (i < (int)danhSachMu.size() - 1) cout << " * ";
    }
    cout << " = " << tauN << endl;

    // --- Cách 2: Duyệt trực tiếp (kiểm chứng) ---
    int tauKiemTra = demUocSoTrucTiep(n);
    cout << "\nCach 2 (duyet truc tiep kiem chung): tau(" << n << ") = " << tauKiemTra << endl;

    return 0;
}

/*
THỬ VÍ DỤ:
  n = 12 = 2^2 * 3^1 → τ(12) = (2+1)*(1+1) = 6
  n = 36 = 2^2 * 3^2 → τ(36) = (2+1)*(2+1) = 9
  n = 7  = 7^1        → τ(7)  = (1+1) = 2  (số nguyên tố có 2 ước)
  n = 1               → τ(1)  = 1
*/
