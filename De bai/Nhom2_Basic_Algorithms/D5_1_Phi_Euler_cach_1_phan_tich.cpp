/*
============================================================
DẠNG 5.1 - PHI HÀM EULER φ(n) - CÁCH 1: PHÂN TÍCH THỪA SỐ NGUYÊN TỐ
============================================================
ĐỀ BÀI: Cho số nguyên dương n. Tính φ(n) - số lượng số
nguyên trong [1, n] nguyên tố cùng nhau với n.

CÔNG THỨC (Cách 1 - dùng phân tích thừa số nguyên tố):
  Nếu n = p1^e1 * p2^e2 * ... * pk^ek thì:

  φ(n) = n * Π (1 - 1/p_i) = n * (p1-1)/p1 * (p2-1)/p2 * ...

Ví dụ:
  n=12=2^2*3^1 → φ(12) = 12*(1-1/2)*(1-1/3) = 12*1/2*2/3 = 4
  Kiểm tra: {1,5,7,11} cùng nhau với 12 → 4 số ✓

Đặc biệt:
  φ(1)  = 1
  φ(p)  = p-1  (p là số nguyên tố)
  φ(p^k) = p^k - p^(k-1) = p^(k-1) * (p-1)
============================================================
*/
#include <iostream>
#include <vector>
using namespace std;

// Hàm tính φ(n) theo công thức phân tích thừa số nguyên tố
// Tham số: n - số cần tính phi
// Trả về : φ(n)
// Cách làm: duyệt từng thừa số nguyên tố p của n
//   Mỗi lần tìm được p: nhân kết quả với (p-1) rồi chia cho p
//   Tương đương: kq = kq * (1 - 1/p) nhưng giữ nguyên số nguyên
int tinhPhiEuler_Cach1(int n) {
    int phi = n; // Bắt đầu với phi = n, rồi trừ dần
    int tamN = n; // Giữ bản sao để phân tích

    for (int p = 2; p * p <= tamN; p++) {
        if (tamN % p == 0) {
            // p là thừa số nguyên tố của n
            // Áp dụng: phi = phi * (p-1) / p
            phi -= phi / p; // Tương đương phi = phi * (1 - 1/p)
            // Loại bỏ hết p khỏi n
            while (tamN % p == 0) tamN /= p;
        }
    }
    // Nếu còn lại tamN > 1, đó là thừa số nguyên tố lớn nhất
    if (tamN > 1) {
        phi -= phi / tamN;
    }
    return phi;
}

// Hàm hiển thị chi tiết từng bước tính phi
void minhHoaTinhPhi(int n) {
    cout << "Tinh phi(" << n << "):" << endl;
    int phi = n;
    int tamN = n;
    vector<int> cacUocNguyenTo;

    for (int p = 2; p * p <= tamN; p++) {
        if (tamN % p == 0) {
            cacUocNguyenTo.push_back(p);
            phi -= phi / p;
            cout << "  Thua so nguyen to p=" << p
                 << " → phi = phi * (1 - 1/" << p << ") = " << phi << endl;
            while (tamN % p == 0) tamN /= p;
        }
    }
    if (tamN > 1) {
        cacUocNguyenTo.push_back(tamN);
        phi -= phi / tamN;
        cout << "  Thua so nguyen to p=" << tamN
             << " → phi = phi * (1 - 1/" << tamN << ") = " << phi << endl;
    }
    cout << "  => phi(" << n << ") = " << phi << endl;
}

int main() {
    int n;
    cout << "Nhap n: "; cin >> n;

    minhHoaTinhPhi(n);
    cout << "\nKet qua: phi(" << n << ") = " << tinhPhiEuler_Cach1(n) << endl;
    return 0;
}
/* VÍ DỤ:
   n=1  → phi=1
   n=6  → 6=2*3 → phi=6*(1-1/2)*(1-1/3)=2
   n=12 → 12=2^2*3 → phi=4   {1,5,7,11}
   n=7  → 7 nguyên tố → phi=6
*/
