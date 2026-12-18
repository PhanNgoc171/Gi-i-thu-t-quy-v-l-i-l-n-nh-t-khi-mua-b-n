// Chuong 1 - Bai 1: THAP HA NOI (de quy)
#include <iostream>
using namespace std;

long long soBuoc = 0;

void thapHaNoi(int n, char tu, char den, char trung) {
    if (n == 0) return;
    thapHaNoi(n - 1, tu, trung, den);
    soBuoc++;
    cout << "Chuyen dia thu " << n << " tu coc " << tu << " sang coc " << den << "\n";
    thapHaNoi(n - 1, trung, den, tu);
}

int main() {
    int n;
    cout << "Nhap so dia n: ";
    cin >> n;
    thapHaNoi(n, 'A', 'C', 'B');
    cout << "Tong so buoc: " << soBuoc << "\n";
    return 0;
}
