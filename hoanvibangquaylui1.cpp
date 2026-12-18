// Chuong 1 - Bai 3: LIET KE HOAN VI BANG QUAY LUI
#include <iostream>
using namespace std;

int n;
int a[10];
bool dung[10];
long long dem = 0;

void quayLui(int vt) {
    if (vt == n) {
        dem++;
        cout << "Hoan vi " << dem << ": ";
        for (int i = 0; i < n; i++) cout << a[i] << " ";
        cout << "\n";
        return;
    }
    for (int v = 1; v <= n; v++) {
        if (!dung[v]) {
            dung[v] = true;
            a[vt] = v;
            quayLui(vt + 1);
            dung[v] = false;   // quay lui
        }
    }
}

int main() {
    cout << "Nhap n (1 - 9): ";
    cin >> n;
    if (n < 1 || n > 9) {
        cout << "Gia tri khong hop le\n";
        return 0;
    }
    quayLui(0);
    cout << "Tong so hoan vi: " << dem << "\n";
    return 0;
}
