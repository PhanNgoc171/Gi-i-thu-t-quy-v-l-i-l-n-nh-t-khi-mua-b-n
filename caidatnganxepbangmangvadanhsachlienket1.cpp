#include <iostream>
using namespace std;
const int SUC_CHUA = 10; 
struct NganXepMang {
    int d[SUC_CHUA];
    int top;
    void khoiTao() { top = -1; }
    bool rong() { return top == -1; }
    bool day() { return top == SUC_CHUA - 1; }
    void push(int x) { d[++top] = x; }
    int pop() { return d[top--]; }
    int xem() { return d[top]; }
};
struct Nut {
    int giaTri;
    Nut* tiep;
};
struct NganXepDSLK {
    Nut* dinh;
    int soPhanTu;
    void khoiTao() { dinh = 0; soPhanTu = 0; }
    bool rong() { return dinh == 0; }
    void push(int x) {           
        Nut* p = new Nut;
        p->giaTri = x;
        p->tiep = dinh;
        dinh = p;
        soPhanTu++;
    }
    int pop() {                   
        Nut* p = dinh;
        int x = p->giaTri;
        dinh = p->tiep;
        delete p;
        soPhanTu--;
        return x;
    }
    int xem() { return dinh->giaTri; }
    void giaiPhong() { while (!rong()) pop(); }
};

void inTrangThai(NganXepMang& m, NganXepDSLK& l) {
    cout << "   Mang : [";
    for (int i = 0; i <= m.top; i++) cout << " " << m.d[i];
    cout << " ]  top = " << m.top << ", so phan tu = " << m.top + 1 << "\n";
    cout << "   DSLK : dinh";
    for (Nut* p = l.dinh; p != 0; p = p->tiep) cout << " -> " << p->giaTri;
    cout << " -> NULL  (so nut = " << l.soPhanTu << ")\n";
}

int main() {
    NganXepMang m; m.khoiTao();
    NganXepDSLK l; l.khoiTao();

    cout << "NGAN XEP: mang (toi da " << SUC_CHUA << " phan tu) va danh sach lien ket\n";
    int chon = -1;
    while (chon != 0) {
        cout << "\n[1] Push  [2] Pop  [3] Xem dinh  [4] Hien thi  [0] Thoat\nChon: ";
        if (!(cin >> chon)) { cin.clear(); cin.ignore(10000, '\n'); chon = -1; }
        if (chon == 1) {
            int x;
            cout << "Nhap gia tri: ";
            cin >> x;
            if (m.day()) { cout << "-> Ngan xep mang da day, khong the push " << x << "\n"; continue; }
            m.push(x); l.push(x);
            cout << "-> Push " << x << "\n";
            inTrangThai(m, l);
        } else if (chon == 2) {
            if (m.rong()) { cout << "-> Ngan xep rong, khong the pop\n"; continue; }
            int a = m.pop(), b = l.pop();
            cout << "-> Pop: mang tra ve " << a << ", DSLK tra ve " << b << "\n";
            inTrangThai(m, l);
        } else if (chon == 3) {
            if (m.rong()) cout << "-> Ngan xep rong\n";
            else cout << "-> Phan tu dinh: mang = " << m.xem() << ", DSLK = " << l.xem() << "\n";
        } else if (chon == 4) {
            inTrangThai(m, l);
        } else if (chon != 0) {
            cout << "-> Lua chon khong hop le\n";
        }
    }
    l.giaiPhong();   
    cout << "Ket thuc.\n";
    return 0;
}
