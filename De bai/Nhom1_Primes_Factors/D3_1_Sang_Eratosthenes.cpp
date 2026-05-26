/*
============================================================
DẠNG 3.1 - SÀNG ERATOSTHENES - LIỆT KÊ SỐ NGUYÊN TỐ ≤ N
============================================================
ĐỀ BÀI: Cho số nguyên dương N. Dùng thuật toán Sàng Eratosthenes
liệt kê tất cả số nguyên tố ≤ N.

Ý TƯỞNG THUẬT TOÁN:
  1. Tạo mảng danh_dau[0..N], ban đầu tất cả = false (chưa bị gạch)
  2. Với x từ 2 đến sqrt(N):
     - Nếu danh_dau[x] = false (x chưa bị gạch → x là số nguyên tố)
     - Gạch bỏ tất cả bội số của x: 2x, 3x, 4x, ... (đánh dấu = true)
  3. Kết quả: các số chưa bị gạch (danh_dau[i] = false, i >= 2) là số nguyên tố

Độ phức tạp: O(N log log N) - cực nhanh, tiền xử lý một lần dùng mãi
============================================================
*/
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm sàng Eratosthenes
// Tham số: N - giới hạn trên
// Trả về : vector<bool> kích thước N+1
//   danhDau[i] = false → i là số nguyên tố
//   danhDau[i] = true  → i là hợp số (đã bị gạch bỏ)
vector<bool> sangEratosthenes(int N) {
    // Khởi tạo: tất cả chưa bị gạch (giả sử đều là nguyên tố)
    vector<bool> danhDau(N + 1, false);

    // 0 và 1 không phải số nguyên tố, đánh dấu gạch bỏ
    danhDau[0] = danhDau[1] = true;

    // Duyệt từ 2 đến sqrt(N)
    for (int x = 2; x <= sqrt(N); x++) {
        if (!danhDau[x]) { // x chưa bị gạch → x là số nguyên tố
            // Gạch bỏ tất cả bội của x, bắt đầu từ x*x
            // (Vì x*2, x*3, ..., x*(x-1) đã được gạch bởi 2, 3, ..., x-1 rồi)
            for (int boiSo = x * x; boiSo <= N; boiSo += x) {
                danhDau[boiSo] = true;
            }
        }
    }
    return danhDau;
}

// Hàm lấy danh sách số nguyên tố từ mảng sàng
// Tham số:
//   danhDau - mảng đánh dấu từ sangEratosthenes
//   N       - giới hạn trên
// Trả về : vector chứa các số nguyên tố ≤ N
vector<int> layDanhSachNguyenTo(const vector<bool>& danhDau, int N) {
    vector<int> danhSach;
    for (int i = 2; i <= N; i++) {
        if (!danhDau[i]) danhSach.push_back(i);
    }
    return danhSach;
}

int main() {
    int N;
    cout << "Nhap N: "; cin >> N;

    vector<bool> danhDau = sangEratosthenes(N);
    vector<int> nguyenTo = layDanhSachNguyenTo(danhDau, N);

    cout << "Cac so nguyen to tu 2 den " << N << ":" << endl;
    for (int p : nguyenTo) cout << p << " ";
    cout << endl;
    cout << "Tong cong: " << nguyenTo.size() << " so nguyen to" << endl;

    // Demo tra cứu nhanh O(1)
    cout << "\n[Demo tra cuu nhanh] Kiem tra so nguyen to sau khi sang:" << endl;
    int test;
    cout << "Kiem tra so nao? "; cin >> test;
    if (test >= 0 && test <= N) {
        cout << test << (danhDau[test] ? " KHONG phai" : " LA") << " so nguyen to" << endl;
    }
    return 0;
}
/* VÍ DỤ:
   N=30 → 2 3 5 7 11 13 17 19 23 29 (10 số)
   N=10 → 2 3 5 7 (4 số)
*/
