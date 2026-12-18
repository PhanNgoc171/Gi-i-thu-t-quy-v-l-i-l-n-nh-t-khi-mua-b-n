// Chuong 1 - Bai 4: KHU DE QUY BANG NGAN XEP (Thap Ha Noi khong de quy)
// Ngan xep tu cai dat bang mang. Nhiem vu: loai 0 = GIAI(n), loai 1 = CHUYEN(dia)
#include <iostream>
using namespace std;

struct NhiemVu {
    int loai, n;
    char tu, den, trung;
};

struct NganXep {
    NhiemVu d[1000];
    int top;
    void khoiTao() { top = -1; }
    bool rong() { return top == -1; }
    void push(NhiemVu x) { d[++top] = x; }
    NhiemVu pop() { return d[top--]; }
};

NhiemVu tao(int loai, int n, char tu, char den, char trung) {
    NhiemVu t;
    t.loai = loai; t.n = n; t.tu = tu; t.den = den; t.trung = trung;
    return t;
}

int main() {
    int n;
    cout << "Nhap so dia n: ";
    cin >> n;
    if (n < 1 || n > 20) {
        cout << "Gia tri khong hop le\n";
        return 0;
    }
    NganXep s;
    s.khoiTao();
    s.push(tao(0, n, 'A', 'C', 'B'));
    long long soBuoc = 0;
    while (!s.rong()) {
        NhiemVu t = s.pop();
        if (t.loai == 1) {
            soBuoc++;
            cout << "Chuyen dia thu " << t.n << " tu coc " << t.tu << " sang coc " << t.den << "\n";
        } else if (t.n > 0) {
            // day theo thu tu nguoc de GIAI(n-1, tu->trung) duoc lay ra truoc
            s.push(tao(0, t.n - 1, t.trung, t.den, t.tu));
            s.push(tao(1, t.n, t.tu, t.den, ' '));
            s.push(tao(0, t.n - 1, t.tu, t.trung, t.den));
        }
    }
    cout << "Tong so buoc: " << soBuoc << "\n";
    return 0;
}
