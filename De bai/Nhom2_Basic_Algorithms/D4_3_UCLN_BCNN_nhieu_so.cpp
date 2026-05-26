/*
============================================================
DẠNG 4.3 - UCLN VÀ BCNN CỦA NHIỀU SỐ
============================================================
ĐỀ BÀI: Cho dãy n số nguyên dương a1, a2, ..., an.
Tính UCLN và BCNN của cả dãy.

TÍNH CHẤT MỞ RỘNG:
  UCLN(a1, a2, ..., an) = UCLN(UCLN(a1, a2), a3, ...)
  BCNN(a1, a2, ..., an) = BCNN(BCNN(a1, a2), a3, ...)

  Tức là: tính lần lượt từng cặp từ trái sang phải.

Ví dụ: UCLN(12, 18, 24) = UCLN(UCLN(12,18), 24) = UCLN(6, 24) = 6
============================================================
*/
#include <iostream>
#include <vector>
using namespace std;

// Hàm tính UCLN của hai số
int tinhUCLN(int a, int b) {
    return b == 0 ? a : tinhUCLN(b, a % b);
}

// Hàm tính BCNN của hai số
// Chia trước để tránh tràn số
long long tinhBCNN(long long a, long long b) {
    long long ucln = tinhUCLN(a, b);
    return (a / ucln) * b;
}

// Hàm tính UCLN của cả mảng
// Tham số: mangSo - danh sách các số
// Trả về : UCLN của tất cả phần tử
// Ý tưởng: UCLN(a1,...,an) = UCLN(UCLN(a1,a2), a3, ...)
int tinhUCLNMang(const vector<int>& mangSo) {
    int ketQua = mangSo[0]; // Bắt đầu với phần tử đầu
    for (int i = 1; i < (int)mangSo.size(); i++) {
        ketQua = tinhUCLN(ketQua, mangSo[i]); // Cập nhật UCLN liên tiếp
    }
    return ketQua;
}

// Hàm tính BCNN của cả mảng
// Tham số: mangSo - danh sách các số
// Trả về : BCNN của tất cả phần tử
long long tinhBCNNMang(const vector<int>& mangSo) {
    long long ketQua = mangSo[0];
    for (int i = 1; i < (int)mangSo.size(); i++) {
        ketQua = tinhBCNN(ketQua, mangSo[i]);
    }
    return ketQua;
}

int main() {
    int n;
    cout << "Nhap so luong phan tu n: "; cin >> n;

    vector<int> mangSo(n);
    cout << "Nhap " << n << " so: ";
    for (int i = 0; i < n; i++) cin >> mangSo[i];

    cout << "\nDanh sach: ";
    for (int x : mangSo) cout << x << " ";
    cout << endl;

    int ucln = tinhUCLNMang(mangSo);
    long long bcnn = tinhBCNNMang(mangSo);

    cout << "UCLN = " << ucln << endl;
    cout << "BCNN = " << bcnn << endl;
    return 0;
}
/* VÍ DỤ:
   n=3, [12, 18, 24] → UCLN=6, BCNN=72
   n=4, [4, 6, 10, 15] → UCLN=1, BCNN=60
   n=2, [35, 14]     → UCLN=7, BCNN=70
*/
