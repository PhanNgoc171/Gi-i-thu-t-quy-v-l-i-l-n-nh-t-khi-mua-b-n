// Chuong 2 - Bai 3: SAP XEP NOI BOT (Bubble Sort) - in bang tung luot
#include <iostream>
using namespace std;

// ---- Phan in bang (tu viet, khong dung thu vien dinh dang) ----
struct Nhan {
    char s[80]; int len;
    void xoa() { len = 0; s[0] = 0; }
    void them(const char* t) { for (int i = 0; t[i] && len < 78; i++) s[len++] = t[i]; s[len] = 0; }
    void them(int v) {
        if (v < 0) { them("-"); v = -v; }
        char tmp[12]; int k = 0;
        if (v == 0) tmp[k++] = '0';
        while (v > 0) { tmp[k++] = '0' + v % 10; v /= 10; }
        while (k > 0 && len < 78) s[len++] = tmp[--k];
        s[len] = 0;
    }
};
void lap(char c, int k) { for (int i = 0; i < k; i++) cout << c; }
int doDai(int v) { int d = 1; if (v < 0) { d++; v = -v; } while (v >= 10) { v /= 10; d++; } return d; }
void gach(int n) {
    cout << '+'; lap('-', 34);
    for (int i = 0; i < n; i++) { cout << '+'; lap('-', 7); }
    cout << "+\n";
}
// In 1 hang: nhan + mang; phan tu o vi tri m1, m2 duoc danh dau [ ]
void inHang(Nhan& nh, int a[], int n, int m1, int m2) {
    cout << "| " << nh.s; lap(' ', 32 - nh.len); cout << " ";
    for (int i = 0; i < n; i++) {
        cout << "| ";
        if (i == m1 || i == m2) { cout << '[' << a[i] << ']'; lap(' ', 5 - (doDai(a[i]) + 2)); }
        else { cout << a[i]; lap(' ', 5 - doDai(a[i])); }
        cout << " ";
    }
    cout << "|\n";
}
void nhapMang(int& n, int a[]) {
    cout << "Nhap n: ";
    cin >> n;
    if (n < 1 || n > 20) { cout << "n phai tu 1 den 20\n"; n = 0; return; }
    cout << "Nhap day so: ";
    for (int i = 0; i < n; i++) cin >> a[i];
}
void hangDau(const char* ten, int a[], int n) {
    Nhan nh; nh.xoa(); nh.them(ten);
    cout << "\n"; gach(n); inHang(nh, a, n, -1, -1); gach(n);
}
void inTong(long long ss, long long dc, const char* tenDc) {
    cout << "\nSo lan so sanh: " << ss << " | " << tenDc << ": " << dc << "\n";
}

int main() {
    int n, a[20];
    nhapMang(n, a);
    if (n == 0) return 0;
    long long ss = 0, dc = 0;
    hangDau("Day ban dau", a, n);
    for (int i = 0; i < n - 1; i++) {
        int dd = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            ss++;
            if (a[j] > a[j + 1]) { int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; dc++; dd++; }
        }
        Nhan nh; nh.xoa();
        nh.them("Luot "); nh.them(i + 1);
        if (dd == 0) nh.them(": khong doi -> dung");
        else { nh.them(": doi "); nh.them(dd); nh.them(" cap, chot o "); nh.them(n - i); }
        inHang(nh, a, n, n - 1 - i, -1);
        gach(n);
        if (dd == 0) break;
    }
    Nhan kq; kq.xoa(); kq.them("Ket qua (tang dan)");
    inHang(kq, a, n, -1, -1); gach(n);
    inTong(ss, dc, "So lan doi cho");
    return 0;
}
