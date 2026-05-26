/*
============================================================
DẠNG 7.1 - LŨY THỪA MODULAR: TÍNH x^n mod m
============================================================
ĐỀ BÀI: Cho x, n, m. Tính x^n mod m với n có thể rất lớn
(hàng triệu, hàng tỷ). Yêu cầu độ phức tạp O(log n).

VẤN ĐỀ: Duyệt thẳng n lần nhân là O(n) - quá chậm khi n lớn.

GIẢI PHÁP: Binary Exponentiation (Bình phương nhanh)
  Ý tưởng: x^n = (x^(n/2))^2     nếu n chẵn
            x^n = x * (x^(n/2))^2  nếu n lẻ

Ví dụ: 2^10 = (2^5)^2 = (2*(2^2)^2)^2
  → Chỉ cần ~log2(10) ≈ 4 phép nhân thay vì 10 phép
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính x^n mod m theo đệ quy (Binary Exponentiation)
// Tham số: x - cơ số, n - số mũ, m - modulo
// Trả về : x^n mod m
// Ý tưởng: Chia đôi số mũ ở mỗi bước đệ quy → O(log n)
long long luyThuaMod_DeQuy(long long x, long long n, long long m) {
    if (n == 0) return 1 % m; // x^0 = 1, trường hợp cơ sở
    long long nua = luyThuaMod_DeQuy(x, n / 2, m); // Tính x^(n/2)
    nua = (nua * nua) % m;                           // Bình phương: (x^(n/2))^2
    if (n % 2 == 1) {
        nua = (nua * x) % m; // Nếu n lẻ: nhân thêm x một lần
    }
    return nua;
}

// Hàm tính x^n mod m bằng vòng lặp (không đệ quy - tốt hơn về bộ nhớ)
// Tham số: x - cơ số, n - số mũ, m - modulo
// Trả về : x^n mod m
// Cách làm: xét từng bit của n từ phải sang trái
//   Nếu bit hiện tại = 1 → nhân kết quả với x hiện tại
//   Sau mỗi bước: bình phương x và dịch n sang phải 1 bit
long long luyThuaMod_VongLap(long long x, long long n, long long m) {
    long long ketQua = 1;
    x = x % m; // Rút gọn x trước khi bắt đầu
    while (n > 0) {
        if (n % 2 == 1) {          // Bit cuối của n là 1?
            ketQua = (ketQua * x) % m; // Nhân kết quả với x
        }
        n = n / 2;     // Dịch n sang phải 1 bit (chia đôi)
        x = (x * x) % m; // Bình phương x
    }
    return ketQua;
}

// Hàm minh họa từng bước tính
void minhHoa(long long x, long long n, long long m) {
    cout << "\nMinh hoa tinh " << x << "^" << n << " mod " << m << ":" << endl;
    long long ketQua = 1;
    long long xHienTai = x % m;
    long long nHienTai = n;
    int buoc = 1;
    while (nHienTai > 0) {
        if (nHienTai % 2 == 1) {
            cout << "  Buoc " << buoc << ": bit=1, ket_qua = " << ketQua
                 << " * " << xHienTai << " mod " << m << " = ";
            ketQua = (ketQua * xHienTai) % m;
            cout << ketQua << endl;
        } else {
            cout << "  Buoc " << buoc << ": bit=0, bo qua" << endl;
        }
        nHienTai /= 2;
        xHienTai = (xHienTai * xHienTai) % m;
        buoc++;
    }
    cout << "  => " << x << "^" << n << " mod " << m << " = " << ketQua << endl;
}

int main() {
    long long x, n, m;
    cout << "Nhap x (co so): "; cin >> x;
    cout << "Nhap n (so mu): "; cin >> n;
    cout << "Nhap m (modulo): "; cin >> m;

    long long kq1 = luyThuaMod_DeQuy(x, n, m);
    long long kq2 = luyThuaMod_VongLap(x, n, m);

    cout << "\nCach 1 (de quy) : " << x << "^" << n << " mod " << m << " = " << kq1 << endl;
    cout << "Cach 2 (vong lap): " << x << "^" << n << " mod " << m << " = " << kq2 << endl;

    if (n <= 20) minhHoa(x, n, m);
    return 0;
}
/* VÍ DỤ:
   x=2, n=10, m=1000 → 1024 mod 1000 = 24
   x=3, n=100, m=7   → 3^100 mod 7 = ?  (dùng định lý Fermat: 3^6≡1 → 3^96≡1 → 3^100≡3^4=81≡4)
*/
