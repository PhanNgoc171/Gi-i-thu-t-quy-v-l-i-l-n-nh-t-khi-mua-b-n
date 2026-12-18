// Chuong 2 - Bai 4: SAP XEP NHANH (Quick Sort) - moi lan chia mot hang
// Chot lay o giua doan, dua ve cuoi roi chia kieu Lomuto.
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

int n, a[20];
long long ss = 0, dc = 0;

void nhanh(int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    if (mid != r) { int t = a[mid]; a[mid] = a[r]; a[r] = t; dc++; }
    int p = a[r], i = l - 1;
    for (int j = l; j < r; j++) {
        ss++;
        if (a[j] < p) {
            i++;
            if (i != j) { int t = a[i]; a[i] = a[j]; a[j] = t; dc++; }
        }
    }
    if (i + 1 != r) { int t = a[i + 1]; a[i + 1] = a[r]; a[r] = t; dc++; }
    int vt = i + 1;
    Nhan nh; nh.xoa();
    nh.them("Chia ["); nh.them(l + 1); nh.them(".."); nh.them(r + 1);
    nh.them("], chot="); nh.them(p);
    inHang(nh, a, n, vt, -1);
    gach(n);
    nhanh(l, vt - 1);
    nhanh(vt + 1, r);
}

int main() {
    nhapMang(n, a);
    if (n == 0) return 0;
    hangDau("Day ban dau", a, n);
    nhanh(0, n - 1);
    Nhan kq; kq.xoa(); kq.them("Ket qua (tang dan)");
    inHang(kq, a, n, -1, -1); gach(n);
    inTong(ss, dc, "So lan doi cho");
    return 0;
}
