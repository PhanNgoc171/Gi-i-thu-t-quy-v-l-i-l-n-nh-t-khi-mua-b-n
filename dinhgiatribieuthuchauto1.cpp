#include <iostream>
using namespace std;
struct Chuoi {
    char s[200]; int len;
    void xoa() { len = 0; s[0] = 0; }
    void kyTu(char c) { if (len < 198) { s[len++] = c; s[len] = 0; } }
    void str(const char* t) { for (int i = 0; t[i]; i++) kyTu(t[i]); }
    void soNguyen(long long v) {
        if (v < 0) { kyTu('-'); v = -v; }
        char t[24]; int k = 0;
        if (v == 0) t[k++] = '0';
        while (v > 0) { t[k++] = '0' + (int)(v % 10); v /= 10; }
        while (k > 0) kyTu(t[--k]);
    }
    void soThuc(double v) {     
        if (v < 0) { kyTu('-'); v = -v; }
        long long ip = (long long)v;
        long long f = (long long)((v - ip) * 10000 + 0.5);
        if (f >= 10000) { ip++; f -= 10000; }
        soNguyen(ip);
        if (f > 0) {
            char d[4] = { (char)('0' + f / 1000 % 10), (char)('0' + f / 100 % 10),
                          (char)('0' + f / 10 % 10), (char)('0' + f % 10) };
            int k = 4;
            while (k > 0 && d[k - 1] == '0') k--;
            kyTu('.');
            for (int i = 0; i < k; i++) kyTu(d[i]);
        }
    }
};
void lap(char c, int k) { for (int i = 0; i < k; i++) cout << c; }
void o(Chuoi& c, int w) { cout << "| " << c.s; lap(' ', w - c.len); cout << " "; }
const int W1 = 4, W2 = 6, W3 = 50, W4 = 24;
void gach() {
    cout << '+'; lap('-', W1 + 2); cout << '+'; lap('-', W2 + 2);
    cout << '+'; lap('-', W3 + 2); cout << '+'; lap('-', W4 + 2); cout << "+\n";
}
double st[100];
int top = -1;
void push(double x) { st[++top] = x; }
double pop() { return st[top--]; }

bool luyThua(double a, double b, double& kq) {
    if (b != (double)(long long)b) return false;   
    long long e = (long long)b;
    bool am = e < 0;
    if (am) e = -e;
    double r = 1;
    for (long long i = 0; i < e; i++) r *= a;
    if (am) { if (r == 0) return false; r = 1 / r; }
    kq = r;
    return true;
}

void dongBang(int buoc, const char* doc, Chuoi& xl) {
    Chuoi c1, c2, c4;
    c1.xoa(); c1.soNguyen(buoc);
    c2.xoa(); c2.str(doc);
    c4.xoa(); c4.kyTu('[');
    for (int i = 0; i <= top; i++) { if (i > 0) c4.kyTu(' '); c4.soThuc(st[i]); }
    c4.kyTu(']');
    o(c1, W1); o(c2, W2); o(xl, W3); o(c4, W4); cout << "|\n";
}

int main() {
    char buf[300];
    cout << "Nhap bieu thuc hau to (cach nhau dau cach): ";
    cin.getline(buf, 300);
    cout << "\nHau to: " << buf << "\n\n";
    gach();
    Chuoi h1, h2, h3, h4;
    h1.xoa(); h1.str("Buoc"); h2.xoa(); h2.str("Doc");
    h3.xoa(); h3.str("Xu ly"); h4.xoa(); h4.str("Ngan xep (day -> dinh)");
    o(h1, W1); o(h2, W2); o(h3, W3); o(h4, W4); cout << "|\n";
    gach();

    int i = 0, buoc = 0;
    while (buf[i]) {
        while (buf[i] == ' ') i++;
        if (!buf[i]) break;
        char tok[40]; int tl = 0;
        while (buf[i] && buf[i] != ' ' && tl < 38) tok[tl++] = buf[i++];
        tok[tl] = 0;
        buoc++;
        Chuoi xl; xl.xoa();

        bool laSo = (tok[0] >= '0' && tok[0] <= '9') ||
                    (tl > 1 && (tok[0] == '-' || tok[0] == '.') && ((tok[1] >= '0' && tok[1] <= '9') || tok[1] == '.'));
        if (laSo) {
            int p = 0; bool am = false;
            if (tok[0] == '-') { am = true; p = 1; }
            double v = 0;
            while (tok[p] >= '0' && tok[p] <= '9') v = v * 10 + (tok[p++] - '0');
            if (tok[p] == '.') {
                p++;
                double h = 0.1;
                while (tok[p] >= '0' && tok[p] <= '9') { v += (tok[p++] - '0') * h; h /= 10; }
            }
            if (tok[p] != 0) { cout << "Loi: toan hang khong hop le '" << tok << "'\n"; return 0; }
            if (am) v = -v;
            push(v);
            xl.str("toan hang "); xl.soThuc(v); xl.str(" -> day vao");
        } else if (tl == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*' || tok[0] == '/' || tok[0] == '^')) {
            if (top < 1) { cout << "Loi: thieu toan hang cho toan tu '" << tok[0] << "'\n"; return 0; }
            double b = pop(), a = pop(), r = 0;
            bool ok = true;
            if (tok[0] == '+') r = a + b;
            else if (tok[0] == '-') r = a - b;
            else if (tok[0] == '*') r = a * b;
            else if (tok[0] == '/') { if (b == 0) ok = false; else r = a / b; }
            else ok = luyThua(a, b, r);
            if (!ok) { cout << "Loi: khong tinh duoc " ; Chuoi e; e.xoa(); e.soThuc(a); e.kyTu(' '); e.kyTu(tok[0]); e.kyTu(' '); e.soThuc(b); cout << e.s << " (chia cho 0 hoac mu khong hop le)\n"; return 0; }
            push(r);
            xl.str("lay "); xl.soThuc(b); xl.str(" va "); xl.soThuc(a); xl.str(": ");
            xl.soThuc(a); xl.kyTu(' '); xl.kyTu(tok[0]); xl.kyTu(' '); xl.soThuc(b);
            xl.str(" = "); xl.soThuc(r); xl.str(", day lai");
        } else {
            cout << "Loi: ky hieu khong hop le '" << tok << "'\n";
            return 0;
        }
        dongBang(buoc, tok, xl);
    }
    gach();
    if (top != 0) { cout << "Loi: bieu thuc hau to khong hop le (ngan xep con " << top + 1 << " phan tu)\n"; return 0; }
    Chuoi kq; kq.xoa(); kq.soThuc(st[0]);
    cout << "Gia tri bieu thuc = " << kq.s << "\n";
    return 0;
}
