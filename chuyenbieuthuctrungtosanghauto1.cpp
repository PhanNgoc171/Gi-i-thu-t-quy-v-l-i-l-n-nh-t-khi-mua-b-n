#include <iostream>
using namespace std;

struct Chuoi {
    char s[200]; int len;
    void xoa() { len = 0; s[0] = 0; }
    void kyTu(char c) { if (len < 198) { s[len++] = c; s[len] = 0; } }
    void str(const char* t) { for (int i = 0; t[i]; i++) kyTu(t[i]); }
};
void lap(char c, int k) { for (int i = 0; i < k; i++) cout << c; }
void o(Chuoi& c, int w) { cout << "| " << c.s; lap(' ', w - c.len); cout << " "; }
void oSo(int v, int w) {
    char t[12]; int k = 0, len;
    if (v == 0) t[k++] = '0';
    while (v > 0) { t[k++] = '0' + v % 10; v /= 10; }
    len = k;
    cout << "| ";
    while (k > 0) cout << t[--k];
    lap(' ', w - len); cout << " ";
}
const int W1 = 4, W2 = 5, W3 = 46, W4 = 14, W5 = 18;
void gach() {
    cout << '+'; lap('-', W1 + 2);
    cout << '+'; lap('-', W2 + 2);
    cout << '+'; lap('-', W3 + 2);
    cout << '+'; lap('-', W4 + 2);
    cout << '+'; lap('-', W5 + 2);
    cout << "+\n";
}
char st[100];
int top = -1;
void push(char c) { st[++top] = c; }
char pop() { return st[top--]; }

int uuTien(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}
bool laToanHang(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}
void chupNganXep(Chuoi& c) {
    c.xoa(); c.kyTu('[');
    for (int i = 0; i <= top; i++) c.kyTu(st[i]);
    c.kyTu(']');
}

int main() {
    char nhap[200], bt[200];
    int n = 0;
    cout << "Nhap bieu thuc trung to: ";
    cin.getline(nhap, 200);
    for (int i = 0; nhap[i]; i++) if (nhap[i] != ' ') bt[n++] = nhap[i];
    bt[n] = 0;

    Chuoi hauTo; hauTo.xoa();
    cout << "\nTrung to: " << bt << "\n\n";
    gach();
    Chuoi h1, h2, h3, h4, h5;
    h1.xoa(); h1.str("Buoc"); h2.xoa(); h2.str("Doc");
    h3.xoa(); h3.str("Xu ly"); h4.xoa(); h4.str("Ngan xep"); h5.xoa(); h5.str("Hau to");
    o(h1, W1); o(h2, W2); o(h3, W3); o(h4, W4); o(h5, W5); cout << "|\n";
    gach();

    int buoc = 0;
    bool loi = false;
    for (int i = 0; i < n && !loi; i++) {
        char c = bt[i];
        Chuoi xl, ds; xl.xoa();
        if (laToanHang(c)) {
            hauTo.kyTu(c);
            xl.str("toan hang -> ghi ra hau to");
        } else if (c == '(') {
            push(c);
            xl.str("( -> day vao ngan xep");
        } else if (c == ')') {
            xl.str("lay ra den khi gap (:");
            bool thay = false;
            while (top >= 0) {
                char t = pop();
                if (t == '(') { thay = true; break; }
                hauTo.kyTu(t); xl.kyTu(' '); xl.kyTu(t);
            }
            if (!thay) { cout << "Loi: thua dau ngoac dong ')'\n"; loi = true; break; }
        } else if (uuTien(c) > 0) {
            bool coLay = false;
            xl.str("lay ra");
            while (top >= 0 && st[top] != '(' &&
                   (uuTien(st[top]) > uuTien(c) || (uuTien(st[top]) == uuTien(c) && c != '^'))) {
                char t = pop();
                hauTo.kyTu(t); xl.kyTu(' '); xl.kyTu(t);
                coLay = true;
            }
            if (!coLay) { xl.xoa(); }
            else xl.str(", ");
            push(c);
            xl.str("day "); xl.kyTu(c); xl.str(" vao ngan xep");
        } else {
            cout << "Loi: ky tu khong hop le '" << c << "'\n"; loi = true; break;
        }
        buoc++;
        Chuoi k; k.xoa(); k.kyTu(c);
        chupNganXep(ds);
        oSo(buoc, W1); o(k, W2); o(xl, W3); o(ds, W4); o(hauTo, W5); cout << "|\n";
    }
    if (loi) return 0;
    if (top >= 0) {
        Chuoi xl, ds; xl.xoa(); xl.str("het chuoi, lay not ngan xep:");
        while (top >= 0) {
            char t = pop();
            if (t == '(') { cout << "Loi: thieu dau ngoac dong\n"; return 0; }
            hauTo.kyTu(t); xl.kyTu(' '); xl.kyTu(t);
        }
        buoc++;
        Chuoi k; k.xoa(); k.str("HET");
        chupNganXep(ds);
        oSo(buoc, W1); o(k, W2); o(xl, W3); o(ds, W4); o(hauTo, W5); cout << "|\n";
    }
    gach();
    cout << "Hau to: " << hauTo.s << "\n";
    return 0;
}
