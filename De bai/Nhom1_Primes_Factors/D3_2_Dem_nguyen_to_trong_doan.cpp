/*
============================================================
DẠNG 3.2 - ĐẾM VÀ TÍNH TỔNG SỐ NGUYÊN TỐ TRONG ĐOẠN [A, B]
============================================================
ĐỀ BÀI: Cho hai số a và b. Dùng Sàng Eratosthenes:
  (1) Đếm số lượng số nguyên tố trong [a, b]
  (2) Tính tổng các số nguyên tố trong [a, b]

Ứng dụng: Sàng trước từ 2 đến B, sau đó tra cứu O(1) từng phần tử.
============================================================
*/
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm sàng Eratosthenes cơ bản đến N
// danhDau[i] = false → i là số nguyên tố
vector<bool> sangEratosthenes(int N) {
    vector<bool> danhDau(N + 1, false);
    danhDau[0] = danhDau[1] = true;
    for (int x = 2; x <= sqrt(N); x++) {
        if (!danhDau[x]) {
            for (int boiSo = x * x; boiSo <= N; boiSo += x)
                danhDau[boiSo] = true;
        }
    }
    return danhDau;
}

// Hàm đếm số nguyên tố trong [a, b] dùng mảng sàng
// Tham số:
//   danhDau - mảng đánh dấu từ sàng
//   a, b    - giới hạn đoạn cần đếm
// Trả về : số lượng số nguyên tố trong [a, b]
int demNguyenToDoan(const vector<bool>& danhDau, int a, int b) {
    int dem = 0;
    for (int i = a; i <= b; i++) {
        if (!danhDau[i]) dem++; // danhDau[i]=false → i là nguyên tố
    }
    return dem;
}

// Hàm tính tổng số nguyên tố trong [a, b]
// Dùng long long vì tổng có thể lớn
long long tongNguyenToDoan(const vector<bool>& danhDau, int a, int b) {
    long long tong = 0;
    for (int i = a; i <= b; i++) {
        if (!danhDau[i]) tong += i;
    }
    return tong;
}

// Hàm liệt kê số nguyên tố trong [a, b]
void lietKeNguyenToDoan(const vector<bool>& danhDau, int a, int b) {
    cout << "Cac so nguyen to trong [" << a << ", " << b << "]: ";
    for (int i = a; i <= b; i++) {
        if (!danhDau[i]) cout << i << " ";
    }
    cout << endl;
}

int main() {
    int a, b;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap b: "; cin >> b;

    // Sàng từ 0 đến b (một lần duy nhất, sau đó tra cứu O(1))
    vector<bool> danhDau = sangEratosthenes(b);

    lietKeNguyenToDoan(danhDau, max(a, 2), b);
    cout << "So luong: " << demNguyenToDoan(danhDau, max(a, 2), b) << endl;
    cout << "Tong    : " << tongNguyenToDoan(danhDau, max(a, 2), b) << endl;
    return 0;
}
/* VÍ DỤ:
   a=10, b=30 → 11 13 17 19 23 29 | Sl=6 | Tong=112
   a=1,  b=20 → 2 3 5 7 11 13 17 19 | Sl=8 | Tong=77
*/
