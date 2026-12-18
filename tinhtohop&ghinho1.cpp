// Chuong 1 - Bai 2: TO HOP C(n,k) VA KY THUAT GHI NHO
// C(n,k) = C(n-1,k-1) + C(n-1,k) ; C(n,0) = C(n,n) = 1
#include <iostream>
using namespace std;

long long memo[31][31];   // -1 = chua tinh
long long soBuoc = 0;

long long C(int n, int k) {
    if (k == 0 || k == n) return 1;
    if (memo[n][k] != -1) return memo[n][k];   // da co trong bang nho
    long long a = C(n - 1, k - 1);
    long long b = C(n - 1, k);
    memo[n][k] = a + b;
    soBuoc++;
    cout << "C(" << n << "," << k << ") = C(" << n - 1 << "," << k - 1 << ") + C("
         << n - 1 << "," << k << ") = " << a << " + " << b << " = " << memo[n][k] << "\n";
    return memo[n][k];
}

int main() {
    int n, k;
    cout << "Nhap n (0 - 30): ";
    cin >> n;
    cout << "Nhap k (0 - n): ";
    cin >> k;
    if (n < 0 || n > 30 || k < 0 || k > n) {
        cout << "Gia tri khong hop le\n";
        return 0;
    }
    for (int i = 0; i <= 30; i++)
        for (int j = 0; j <= 30; j++) memo[i][j] = -1;
    long long kq = C(n, k);
    cout << "Ket qua: C(" << n << "," << k << ") = " << kq << "\n";
    cout << "Tong so buoc: " << soBuoc << "\n";
    return 0;
}
