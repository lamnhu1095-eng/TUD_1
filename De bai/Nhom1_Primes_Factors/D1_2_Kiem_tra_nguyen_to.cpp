/*
============================================================
DẠNG 1.2 - KIỂM TRA SỐ NGUYÊN TỐ
============================================================
ĐỀ BÀI: Cho số nguyên dương n. Kiểm tra n có phải số
nguyên tố không? In "YES" nếu là số nguyên tố, "NO" nếu không.

Ví dụ:
  Input: n = 17  → Output: YES
  Input: n = 15  → Output: NO (15 = 3 * 5)

HƯỚNG DẪN:
- Số nguyên tố là số > 1, chỉ chia hết cho 1 và chính nó
- Chỉ cần kiểm tra ước từ 2 đến sqrt(n)
  (vì nếu n = a*b, một trong hai thừa số phải <= sqrt(n))
============================================================
*/

#include <iostream>
#include <cmath>
using namespace std;

// Hàm kiểm tra số nguyên tố
// Tham số: n - số cần kiểm tra
// Trả về : true nếu n là số nguyên tố, false nếu không phải
// Độ phức tạp: O(sqrt(n))
bool kiemTraNguyenTo(int n) {
    // Trường hợp đặc biệt: số <= 1 không phải số nguyên tố
    if (n <= 1) return false;
    // Trường hợp đặc biệt: 2 là số nguyên tố nhỏ nhất
    if (n == 2) return true;
    // Số chẵn > 2 không phải số nguyên tố
    if (n % 2 == 0) return false;
    // Chỉ kiểm tra các số lẻ từ 3 đến sqrt(n)
    // Bước nhảy 2 để bỏ qua số chẵn (tăng tốc gấp đôi)
    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Hàm kiểm tra số nguyên tố (cách đơn giản, dễ hiểu hơn)
// Phù hợp khi giải thích cho người mới học
bool kiemTraNguyenToDonGian(int n) {
    if (n <= 1) return false;
    // Thử chia n cho từng số từ 2 đến sqrt(n)
    for (int uoc = 2; uoc * uoc <= n; uoc++) {
        if (n % uoc == 0) {
            // Tìm được ước → không phải số nguyên tố
            cout << "  [Giai thich] " << n << " chia het cho " << uoc
                 << " (uoc kia la " << n / uoc << ")" << endl;
            return false;
        }
    }
    return true;
}

int main() {
    int n;
    cout << "Nhap so nguyen duong n: ";
    cin >> n;

    cout << "\n--- Cach 1 (toi uu) ---" << endl;
    if (kiemTraNguyenTo(n)) {
        cout << n << " LA so nguyen to. => YES" << endl;
    } else {
        cout << n << " KHONG phai so nguyen to. => NO" << endl;
    }

    cout << "\n--- Cach 2 (giai thich ro) ---" << endl;
    if (kiemTraNguyenToDonGian(n)) {
        cout << n << " LA so nguyen to. => YES" << endl;
    } else {
        cout << n << " KHONG phai so nguyen to. => NO" << endl;
    }

    return 0;
}

/*
THỬ VÍ DỤ:
  Input: n = 17  → YES
  Input: n = 15  → NO (15 chia hết cho 3, ước kia là 5)
  Input: n = 1   → NO
  Input: n = 2   → YES
  Input: n = 49  → NO (49 chia hết cho 7)
*/
