/*
============================================================
DẠNG 2.5 - TÌM TẤT CẢ SỐ HOÀN HẢO ≤ N
============================================================
ĐỀ BÀI: Cho số nguyên dương N. Liệt kê tất cả số hoàn hảo
nhỏ hơn hoặc bằng N.

Lưu ý: Số hoàn hảo rất hiếm. Đến nay chỉ biết:
  6, 28, 496, 8128, 33550336, ...

CÔNG THỨC EULER-MERSENNE (sinh số hoàn hảo chẵn):
  Nếu p là số nguyên tố VÀ M_p = (2^p - 1) cũng là số nguyên tố
  (gọi là số nguyên tố Mersenne) thì:
  n = 2^(p-1) * (2^p - 1)  là số hoàn hảo

Cách kiểm tra chắc chắn: tính tổng ước thật sự và so với n.
============================================================
*/
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Hàm kiểm tra số nguyên tố
bool kiemTraNguyenTo(long long n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (long long i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

// Hàm tính tổng ước thật sự của n
// Trả về: tổng tất cả ước của n trừ n
long long tinhTongUocThatSu(long long n) {
    if (n <= 1) return 0;
    long long tong = 1;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            tong += i;
            if (i != n / i) tong += n / i;
        }
    }
    return tong;
}

// Cách 1: Dùng công thức Euler-Mersenne sinh ra số hoàn hảo
// Tham số: gioiHan - giới hạn trên
// Trả về : danh sách số hoàn hảo ≤ gioiHan
vector<long long> timSoHoanHaoCongThuc(long long gioiHan) {
    vector<long long> ketQua;
    // Thử p từ 2 trở lên
    for (int p = 2; ; p++) {
        // Kiểm tra p có phải số nguyên tố không
        if (!kiemTraNguyenTo(p)) continue;
        // Tính số Mersenne M_p = 2^p - 1
        long long mersenne = (1LL << p) - 1; // 2^p - 1
        if (mersenne > gioiHan) break; // Số Mersenne đã vượt giới hạn
        // Kiểm tra M_p có phải số nguyên tố không
        if (kiemTraNguyenTo(mersenne)) {
            // Số hoàn hảo = 2^(p-1) * M_p
            long long soHoanHao = (1LL << (p - 1)) * mersenne;
            if (soHoanHao <= gioiHan) {
                ketQua.push_back(soHoanHao);
            } else break;
        }
    }
    return ketQua;
}

// Cách 2: Duyệt trực tiếp từ 1 đến N (chỉ phù hợp N nhỏ)
// Tham số: gioiHan - giới hạn trên
vector<long long> timSoHoanHaoDuyet(long long gioiHan) {
    vector<long long> ketQua;
    for (long long n = 2; n <= gioiHan; n++) {
        if (tinhTongUocThatSu(n) == n) {
            ketQua.push_back(n);
        }
    }
    return ketQua;
}

int main() {
    long long N;
    cout << "Nhap N: "; cin >> N;

    cout << "\n--- Cach 1: Cong thuc Euler-Mersenne ---" << endl;
    vector<long long> ds1 = timSoHoanHaoCongThuc(N);
    if (ds1.empty()) cout << "Khong co so hoan hao nao <= " << N << endl;
    else {
        cout << "Cac so hoan hao <= " << N << ": ";
        for (long long x : ds1) cout << x << " ";
        cout << endl;
    }

    // Chỉ dùng cách duyệt nếu N không quá lớn
    if (N <= 10000) {
        cout << "\n--- Cach 2: Duyet truc tiep (kiem chung) ---" << endl;
        vector<long long> ds2 = timSoHoanHaoDuyet(N);
        cout << "Cac so hoan hao <= " << N << ": ";
        for (long long x : ds2) cout << x << " ";
        cout << endl;
    }
    return 0;
}
/* VÍ DỤ:
   N=100   → 6, 28
   N=1000  → 6, 28, 496
   N=10000 → 6, 28, 496, 8128
*/
