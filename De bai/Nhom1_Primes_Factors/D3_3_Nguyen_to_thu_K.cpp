/*
============================================================
DẠNG 3.3 - TÌM SỐ NGUYÊN TỐ THỨ K
============================================================
ĐỀ BÀI: Cho số nguyên dương K. Tìm số nguyên tố thứ K
(đánh số từ 1: số nguyên tố thứ 1 là 2, thứ 2 là 3, ...).

Ví dụ:
  K=1 → 2,  K=2 → 3,  K=3 → 5,  K=10 → 29

Dạng đề mở rộng: In ra K số nguyên tố đầu tiên.
============================================================
*/
#include <iostream>
#include <vector>
using namespace std;

// Hàm kiểm tra số nguyên tố đơn giản
bool kiemTraNguyenTo(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

// Hàm tìm số nguyên tố thứ K (duyệt tuần tự)
// Tham số: K - thứ tự cần tìm
// Trả về : số nguyên tố thứ K
// Cách làm: đếm số nguyên tố gặp được, dừng khi đếm đủ K
int timNguyenToThuK(int K) {
    int dem = 0;       // Đếm số lượng số nguyên tố đã tìm được
    int soHienTai = 1; // Số đang xét
    while (dem < K) {
        soHienTai++;
        if (kiemTraNguyenTo(soHienTai)) dem++;
    }
    return soHienTai;
}

// Hàm liệt kê K số nguyên tố đầu tiên
// Tham số: K - số lượng cần liệt kê
// Trả về : vector chứa K số nguyên tố đầu tiên
vector<int> lietKeKNguyenToDau(int K) {
    vector<int> danhSach;
    int soHienTai = 1;
    while ((int)danhSach.size() < K) {
        soHienTai++;
        if (kiemTraNguyenTo(soHienTai)) {
            danhSach.push_back(soHienTai);
        }
    }
    return danhSach;
}

int main() {
    int K;
    cout << "Nhap K: "; cin >> K;

    // Tìm số nguyên tố thứ K
    int nguyenToThuK = timNguyenToThuK(K);
    cout << "So nguyen to thu " << K << " la: " << nguyenToThuK << endl;

    // Liệt kê K số nguyên tố đầu
    cout << "\n" << K << " so nguyen to dau tien: ";
    vector<int> ds = lietKeKNguyenToDau(K);
    for (int p : ds) cout << p << " ";
    cout << endl;

    return 0;
}
/* VÍ DỤ:
   K=1  → 2
   K=5  → 11   (2,3,5,7,11)
   K=10 → 29   (2,3,5,7,11,13,17,19,23,29)
*/
