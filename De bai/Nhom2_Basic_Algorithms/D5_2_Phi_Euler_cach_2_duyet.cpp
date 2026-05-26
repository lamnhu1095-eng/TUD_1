/*
============================================================
DẠNG 5.2 - PHI HÀM EULER φ(n) - CÁCH 2: DUYỆT KIỂM TRA COPRIME
============================================================
ĐỀ BÀI: Cho số nguyên dương n. Tính φ(n) bằng cách duyệt
trực tiếp từ 1 đến n, đếm các số nguyên tố cùng nhau với n.

Đây là cách 2 mà giảng viên yêu cầu "kiểm tra số N bằng 2 cách".

CÁCH 2: Duyệt i từ 1 đến n, đếm những i có UCLN(i, n) = 1
  → Chậm hơn O(n log n) nhưng dễ hiểu và dùng để KIỂM CHỨNG

So sánh 2 cách:
  Cách 1 (công thức): O(sqrt(n)) - nhanh, dùng trong thực tế
  Cách 2 (duyệt)    : O(n log n) - chậm, dùng để kiểm chứng
============================================================
*/
#include <iostream>
using namespace std;

// Hàm tính UCLN
int tinhUCLN(int a, int b) {
    return b == 0 ? a : tinhUCLN(b, a % b);
}

// Hàm tính phi theo CÁCH 1 (công thức phân tích thừa số)
// Nhanh: O(sqrt(n))
int tinhPhi_Cach1(int n) {
    int phi = n, tam = n;
    for (int p = 2; p * p <= tam; p++) {
        if (tam % p == 0) {
            phi -= phi / p;
            while (tam % p == 0) tam /= p;
        }
    }
    if (tam > 1) phi -= phi / tam;
    return phi;
}

// Hàm tính phi theo CÁCH 2 (duyệt trực tiếp)
// Tham số: n - số cần tính phi
// Trả về : số lượng i trong [1,n] mà UCLN(i,n)=1
// Cách làm: kiểm tra từng số i từ 1 đến n
//   Nếu UCLN(i, n) == 1 → i nguyên tố cùng nhau với n → đếm
int tinhPhi_Cach2(int n) {
    int dem = 0;
    for (int i = 1; i <= n; i++) {
        if (tinhUCLN(i, n) == 1) { // i và n nguyên tố cùng nhau?
            dem++;
        }
    }
    return dem;
}

// Hàm liệt kê tất cả số nguyên tố cùng nhau với n trong [1,n]
// Tham số: n - số cần xét
void lietKeNguyenToCungNhau(int n) {
    cout << "Cac so nguyen to cung nhau voi " << n << " trong [1," << n << "]: ";
    int dem = 0;
    for (int i = 1; i <= n; i++) {
        if (tinhUCLN(i, n) == 1) {
            cout << i << " ";
            dem++;
        }
    }
    cout << endl;
    cout << "Tong cong: " << dem << " so" << endl;
}

int main() {
    int n;
    cout << "Nhap n: "; cin >> n;

    int phi1 = tinhPhi_Cach1(n);
    int phi2 = tinhPhi_Cach2(n);

    cout << "\nCach 1 (cong thuc nhanh O(sqrt(n))): phi(" << n << ") = " << phi1 << endl;
    cout << "Cach 2 (duyet O(n log n))           : phi(" << n << ") = " << phi2 << endl;

    if (phi1 == phi2) cout << "=> Hai cach cho cung ket qua ✓" << endl;
    else cout << "=> Sai! Ket qua khac nhau!" << endl;

    if (n <= 50) { // Chỉ liệt kê nếu n không quá lớn
        cout << endl;
        lietKeNguyenToCungNhau(n);
    }
    return 0;
}
/* VÍ DỤ:
   n=9  → Cùng nhau: {1,2,4,5,7,8} → phi=6
   n=10 → Cùng nhau: {1,3,7,9}     → phi=4
   n=1  → phi=1   n=7 → phi=6
*/
