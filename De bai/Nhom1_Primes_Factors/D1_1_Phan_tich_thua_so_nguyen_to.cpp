/*
============================================================
DẠNG 1.1 - PHÂN TÍCH THỪA SỐ NGUYÊN TỐ
============================================================
ĐỀ BÀI: Cho số nguyên dương n. Hãy phân tích n thành tích
các thừa số nguyên tố dạng:
    n = p1^e1 * p2^e2 * ... * pk^ek
Ví dụ: n = 360 → 360 = 2^3 * 3^2 * 5^1

HƯỚNG DẪN:
- Thử chia n lần lượt cho x = 2, 3, 4, ... sqrt(n)
- Nếu n chia hết cho x thì x là thừa số nguyên tố
- Đếm số lần chia hết (đó là số mũ e)
- Nếu sau vòng lặp n > 1, thì n còn lại chính là thừa số nguyên tố cuối
============================================================
*/

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm kiểm tra số nguyên tố
// Tham số: n - số cần kiểm tra
// Trả về: true nếu n là số nguyên tố, false nếu không
bool kiemTraNguyenTo(int n) {
    if (n <= 1) return false;
    // Chỉ cần kiểm tra đến sqrt(n) là đủ
    // Vì nếu n = a*b thì min(a,b) <= sqrt(n)
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return false;
    }
    return true;
}

// Hàm phân tích thừa số nguyên tố
// Tham số:
//   n      - số cần phân tích
//   danhSachNgTo  - vector lưu các thừa số nguyên tố p1, p2, ...
//   danhSachMu    - vector lưu số mũ tương ứng e1, e2, ...
// Ý tưởng: thử chia n cho từng số x từ 2 đến sqrt(n)
void phanTichThuaSoNguyenTo(int n, vector<int>& danhSachNgTo, vector<int>& danhSachMu) {
    for (int x = 2; x * x <= n; x++) {
        if (n % x == 0) {
            int soMu = 0;
            // Chia hết bao nhiêu lần thì soMu tăng bấy nhiêu
            while (n % x == 0) {
                n /= x;
                soMu++;
            }
            danhSachNgTo.push_back(x);
            danhSachMu.push_back(soMu);
        }
    }
    // Nếu n > 1 sau vòng lặp, n chính là thừa số nguyên tố lớn nhất
    if (n > 1) {
        danhSachNgTo.push_back(n);
        danhSachMu.push_back(1);
    }
}

// Hàm in kết quả phân tích
// Tham số:
//   soGoc        - số ban đầu (trước khi phân tích)
//   danhSachNgTo - danh sách các cơ số nguyên tố
//   danhSachMu   - danh sách số mũ tương ứng
void inKetQua(int soGoc, const vector<int>& danhSachNgTo, const vector<int>& danhSachMu) {
    cout << soGoc << " = ";
    for (int i = 0; i < (int)danhSachNgTo.size(); i++) {
        cout << danhSachNgTo[i];
        if (danhSachMu[i] > 1) {
            cout << "^" << danhSachMu[i];
        }
        if (i < (int)danhSachNgTo.size() - 1) {
            cout << " * ";
        }
    }
    cout << endl;
}

int main() {
    int n;
    cout << "Nhap so nguyen duong n: ";
    cin >> n;

    if (n <= 1) {
        cout << n << " khong phan tich duoc thanh thua so nguyen to." << endl;
        return 0;
    }

    // Kiểm tra xem bản thân n có phải số nguyên tố không
    if (kiemTraNguyenTo(n)) {
        cout << n << " la so nguyen to! Khong can phan tich them." << endl;
        return 0;
    }

    vector<int> danhSachNgTo, danhSachMu;
    phanTichThuaSoNguyenTo(n, danhSachNgTo, danhSachMu);
    inKetQua(n, danhSachNgTo, danhSachMu);

    return 0;
}

/*
THỬ VÍ DỤ:
  Input: n = 360
  Output: 360 = 2^3 * 3^2 * 5

  Input: n = 13
  Output: 13 la so nguyen to!

  Input: n = 1
  Output: 1 khong phan tich duoc thanh thua so nguyen to.
*/
