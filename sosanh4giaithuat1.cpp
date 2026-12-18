// Chuong 2 - Bai 5: THUC NGHIEM SO SANH 4 GIAI THUAT SAP XEP
// Chay Chon, Chen, Noi bot, Nhanh tren cung du lieu; dem so sanh, doi cho/dich, do thoi gian.
#include <iostream>
#include <ctime>      // chi dung clock() de do thoi gian
using namespace std;

const int MAXN = 20000;
int goc[MAXN], a[MAXN];
long long ss, dc;

void chon(int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) { ss++; if (a[j] < a[m]) m = j; }
        if (m != i) { int t = a[i]; a[i] = a[m]; a[m] = t; dc++; }
    }
}
void chen(int n) {
    for (int i = 1; i < n; i++) {
        int x = a[i], j = i - 1;
        while (j >= 0) {
            ss++;
            if (a[j] > x) { a[j + 1] = a[j]; dc++; j--; }
            else break;
        }
        a[j + 1] = x;
    }
}
void noiBot(int n) {
    for (int i = 0; i < n - 1; i++) {
        bool doi = false;
        for (int j = 0; j < n - 1 - i; j++) {
            ss++;
            if (a[j] > a[j + 1]) { int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; dc++; doi = true; }
        }
        if (!doi) break;
    }
}
void nhanh(int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    if (mid != r) { int t = a[mid]; a[mid] = a[r]; a[r] = t; dc++; }
    int p = a[r], i = l - 1;
    for (int j = l; j < r; j++) {
        ss++;
        if (a[j] < p) { i++; if (i != j) { int t = a[i]; a[i] = a[j]; a[j] = t; dc++; } }
    }
    if (i + 1 != r) { int t = a[i + 1]; a[i + 1] = a[r]; a[r] = t; dc++; }
    nhanh(l, i);
    nhanh(i + 2, r);
}

// ---- tien ich in bang ----
void lap(char c, int k) { for (int i = 0; i < k; i++) cout << c; }
int doDai(long long v) { int d = 1; while (v >= 10) { v /= 10; d++; } return d; }
void canTrai(const char* s, int w) { int k = 0; while (s[k]) k++; cout << s; lap(' ', w - k); }
void canPhai(long long v, int w) { lap(' ', w - doDai(v)); cout << v; }
void gach() {
    cout << '+'; lap('-', 14); cout << '+'; lap('-', 14); cout << '+'; lap('-', 14); cout << '+'; lap('-', 10); cout << "+\n";
}
void hang(const char* ten, long long x, long long y, long long ms) {
    cout << "| "; canTrai(ten, 12); cout << " | "; canPhai(x, 12); cout << " | ";
    canPhai(y, 12); cout << " | "; canPhai(ms, 8); cout << " |\n";
}

// Bo sinh so ngau nhien tu viet (LCG)
unsigned long long hat = 12345;
int ngauNhien() {
    hat = hat * 6364136223846793005ULL + 1442695040888963407ULL;
    return (int)((hat >> 33) % 100000);
}

void chay(int n, int loai, const char* ten) {
    cout << "\nDu lieu: " << ten << " (n = " << n << ")\n";
    gach();
    cout << "| "; canTrai("Giai thuat", 12); cout << " | "; canTrai("So sanh", 12);
    cout << " | "; canTrai("Doi/dich", 12); cout << " | "; canTrai("ms", 8); cout << " |\n";
    gach();
    for (int g = 0; g < 4; g++) {
        for (int i = 0; i < n; i++) a[i] = goc[i];
        ss = 0; dc = 0;
        clock_t t0 = clock();
        if (g == 0) chon(n);
        else if (g == 1) chen(n);
        else if (g == 2) noiBot(n);
        else nhanh(0, n - 1);
        clock_t t1 = clock();
        long long ms = (long long)(t1 - t0) * 1000 / CLOCKS_PER_SEC;
        const char* tg[4] = {"Chon", "Chen", "Noi bot", "Nhanh"};
        hang(tg[g], ss, dc, ms);
    }
    gach();
}

int main() {
    int n;
    cout << "Nhap n (so phan tu, 1 - " << MAXN << "): ";
    cin >> n;
    if (n < 1 || n > MAXN) { cout << "n khong hop le\n"; return 0; }

    for (int i = 0; i < n; i++) goc[i] = ngauNhien();
    chay(n, 0, "ngau nhien");
    for (int i = 0; i < n; i++) goc[i] = i;
    chay(n, 1, "da tang dan");
    for (int i = 0; i < n; i++) goc[i] = n - i;
    chay(n, 2, "giam dan");
    return 0;
}
