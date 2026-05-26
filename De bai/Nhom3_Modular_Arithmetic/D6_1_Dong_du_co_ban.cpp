/*
============================================================
DẠNG 6.1 - TÍNH TOÁN ĐỒNG DƯ CƠ BẢN (MODULAR ARITHMETIC)
============================================================
ĐỀ BÀI: Cho a, b, m. Tính các biểu thức sau theo modulo m
và kiểm tra tính đúng đắn:
  (1) (a + b) mod m
  (2) (a - b) mod m
  (3) (a * b) mod m

TÍNH CHẤT CỦA MODULO:
  (a + b) mod m = ((a mod m) + (b mod m)) mod m
  (a - b) mod m = ((a mod m) - (b mod m) + m) mod m  [+m để tránh âm]
  (a * b) mod m = ((a mod m) * (b mod m)) mod m

Ứng dụng: Tính các biểu thức với số rất lớn mà không bị tràn số.
Giảng viên yêu cầu "kiểm tra tính đúng đắn" - tức là so sánh
kết quả tính theo công thức với kết quả tính trực tiếp.
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính (a + b) mod m
// Áp dụng tính chất: (a+b) mod m = ((a mod m) + (b mod m)) mod m
// Dùng long long để tránh tràn khi (a mod m) + (b mod m) gần 2*m
long long congMod(long long a, long long b, long long m) {
    return ((a % m) + (b % m)) % m;
}

// Hàm tính (a - b) mod m
// Thêm m vào để tránh kết quả âm (trong C++ a%m có thể âm nếu a<0)
long long truMod(long long a, long long b, long long m) {
    return ((a % m) - (b % m) + m) % m;
}

// Hàm tính (a * b) mod m
// Áp dụng: (a*b) mod m = ((a mod m) * (b mod m)) mod m
// Tránh tràn: nếu a và b đều gần INT_MAX, dùng long long
long long nhanMod(long long a, long long b, long long m) {
    return ((a % m) * (b % m)) % m;
}

// Hàm kiểm tra tính đúng đắn của công thức modulo
// So sánh kết quả tính trực tiếp (a op b) % m với cách tính theo công thức
void kiemTraTinhDungDan(long long a, long long b, long long m) {
    cout << "\n=== KIEM TRA TINH DUNG DAN ===" << endl;

    // Phép cộng
    long long truc_tiep_cong = (a + b) % m;
    long long cong_thuc_cong = congMod(a, b, m);
    cout << "Phep cong: (" << a << "+" << b << ") mod " << m << endl;
    cout << "  Truc tiep : " << truc_tiep_cong << endl;
    cout << "  Cong thuc : " << cong_thuc_cong << endl;
    cout << "  Ket qua   : " << (truc_tiep_cong == cong_thuc_cong ? "DUNG ✓" : "SAI ✗") << endl;

    // Phép trừ
    long long truc_tiep_tru = ((a - b) % m + m) % m;
    long long cong_thuc_tru = truMod(a, b, m);
    cout << "Phep tru: (" << a << "-" << b << ") mod " << m << endl;
    cout << "  Truc tiep : " << truc_tiep_tru << endl;
    cout << "  Cong thuc : " << cong_thuc_tru << endl;
    cout << "  Ket qua   : " << (truc_tiep_tru == cong_thuc_tru ? "DUNG ✓" : "SAI ✗") << endl;

    // Phép nhân
    long long truc_tiep_nhan = (a * b) % m;
    long long cong_thuc_nhan = nhanMod(a, b, m);
    cout << "Phep nhan: (" << a << "*" << b << ") mod " << m << endl;
    cout << "  Truc tiep : " << truc_tiep_nhan << endl;
    cout << "  Cong thuc : " << cong_thuc_nhan << endl;
    cout << "  Ket qua   : " << (truc_tiep_nhan == cong_thuc_nhan ? "DUNG ✓" : "SAI ✗") << endl;
}

int main() {
    long long a, b, m;
    cout << "Nhap a: "; cin >> a;
    cout << "Nhap b: "; cin >> b;
    cout << "Nhap m: "; cin >> m;

    cout << "\n(a + b) mod m = " << congMod(a, b, m) << endl;
    cout << "(a - b) mod m = " << truMod(a, b, m) << endl;
    cout << "(a * b) mod m = " << nhanMod(a, b, m) << endl;

    kiemTraTinhDungDan(a, b, m);
    return 0;
}
/* VÍ DỤ:
   a=17, b=8, m=5
     (17+8)%5 = 25%5 = 0
     (17-8)%5 = 9%5  = 4
     (17*8)%5 = 136%5 = 1
*/
