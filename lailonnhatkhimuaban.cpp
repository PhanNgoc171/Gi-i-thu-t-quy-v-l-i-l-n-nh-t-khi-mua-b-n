#include <cstdio>
#include <cstring>

#ifdef _WIN32
#include <io.h>
// Tra ve true neu du lieu duoc nhap tu ban phim (khong chuyen huong tu tep)
static bool nhapTuBanPhim() { return _isatty(_fileno(stdin)) != 0; }
#else
#include <unistd.h>
static bool nhapTuBanPhim() { return isatty(fileno(stdin)) != 0; }
#endif

// Giu cua so console lai cho nguoi dung doc ket qua, cho nhan Enter.
static void choNhanEnter() {
    fprintf(stderr, "\nNhan Enter de thoat...");
    int c;
    // Bo phan con lai cua dong vua nhap, roi cho nguoi dung nhan Enter
    while ((c = getchar()) != '\n' && c != EOF) {}
    if (c != EOF) getchar();
}

// ---------------------------------------------------------------------------
// Ngan xep cai dat bang mang dong, tu tang gap doi khi day.
// Luu so nguyen (o bai nay la chi so ngay).
// ---------------------------------------------------------------------------
class NganXep {
private:
    int *data;      // mang chua phan tu
    int soPhanTu;   // so phan tu hien co; dinh la data[soPhanTu - 1]
    int sucChua;    // kich thuoc mang da cap phat

    // Cap phat mang moi gap doi va chep du lieu cu sang: O(n), nhung
    // tinh trung binh (amortized) moi lan push van la O(1).
    void moRong() {
        int sucChuaMoi = sucChua * 2;
        int *moi = new int[sucChuaMoi];
        for (int k = 0; k < soPhanTu; k++) moi[k] = data[k];
        delete[] data;
        data = moi;
        sucChua = sucChuaMoi;
    }

public:
    explicit NganXep(int sucChuaBanDau = 16) {
        if (sucChuaBanDau < 1) sucChuaBanDau = 1;
        sucChua = sucChuaBanDau;
        soPhanTu = 0;
        data = new int[sucChua];
    }

    ~NganXep() { delete[] data; }

    bool rong() const { return soPhanTu == 0; }
    int kichThuoc() const { return soPhanTu; }

    // Day x vao dinh ngan xep: O(1) trung binh
    void push(int x) {
        if (soPhanTu == sucChua) moRong();
        data[soPhanTu++] = x;
    }

    // Lay phan tu o dinh ra khoi ngan xep: O(1)
    int pop() {
        return data[--soPhanTu];
    }

    // Xem phan tu o dinh, khong lay ra: O(1)
    int top() const {
        return data[soPhanTu - 1];
    }

    // Truy cap phan tu thu k tinh tu day (chi dung de in bang trang thai)
    int phanTuThu(int k) const { return data[k]; }

private:
    // Khong cho sao chep (tranh giai phong bo nho hai lan)
    NganXep(const NganXep &);
    NganXep &operator=(const NganXep &);
};

// Ket qua cua bai toan
struct KetQua {
    long long lai;   // lai lon nhat (0 neu khong giao dich)
    int ngayMua;     // chi so tu 1, -1 neu khong giao dich
    int ngayBan;
};

// Ghi noi dung ngan xep vao buf dang "[gia(dNgay) gia(dNgay) ...]" tu day len dinh.
// Chi dung cho che do --trace voi n nho; neu qua dai thi cat bot va them "...".
static void chuoiNganXep(const NganXep &st, const long long *p, char *buf, int size) {
    int len = snprintf(buf, size, "[");
    for (int k = 0; k < st.kichThuoc() && len < size - 8; k++) {
        int ngay = st.phanTuThu(k);
        len += snprintf(buf + len, size - len, "%s%lld(d%d)",
                        k ? " " : "", p[ngay], ngay);
    }
    if (len >= size - 8) {
        strcpy(buf + size - 8, " ...]");
    } else {
        snprintf(buf + len, size - len, "]");
    }
}
// Giai thuat chinh: O(n) thoi gian.
// p[1..n] la gia; trace = true thi in bang trang thai sau moi buoc.
KetQua laiLonNhat(const long long *p, int n, bool trace) {
    KetQua kq;
    kq.lai = 0;
    kq.ngayMua = -1;
    kq.ngayBan = -1;
    // Cap san du cho: truong hop xau nhat gia giam dan, push ca n ngay
    NganXep st(n + 1);

    if (trace) {
        printf("%-5s | %-10s | %-14s | %-28s | %-12s | %s\n",
               "Ngay", "Gia", "Thao tac", "Ngan xep (day -> dinh)",
               "Lai neu ban", "Lai tot nhat");
    }

    for (int i = 1; i <= n; i++) {
        bool daPush = false;
        long long laiHomNay = 0;

        if (st.rong() || p[i] < p[st.top()]) {
            // Gia hom nay thap hon moi ngay truoc: ghi nhan lam "ngay mua" tiem nang.
            // Dung dau < (khong phai <=) de giu ngay SOM nhat khi gia bang nhau.
            st.push(i);
            daPush = true;
        } else {
            // Dinh la ngay co gia thap nhat trong p[1..i-1] -> thu ban hom nay.
            laiHomNay = p[i] - p[st.top()];
            // Chi cap nhat khi lon hon han -> giu ngay ban som nhat
            if (laiHomNay > kq.lai) {
                kq.lai = laiHomNay;
                kq.ngayMua = st.top();
                kq.ngayBan = i;
            }
        }

        if (trace) {
            char thaoTac[32];
            char laiStr[32];
            if (daPush) {
                sprintf(thaoTac, "push(d%d)", i);
                strcpy(laiStr, "-");
            } else {
                sprintf(thaoTac, "ban, mua d%d", st.top());
                sprintf(laiStr, "%lld", laiHomNay);
            }
            char stStr[256];
            chuoiNganXep(st, p, stStr, sizeof(stStr));
            printf("%-5d | %-10lld | %-14s | %-28s | %-12s | %lld\n",
                   i, p[i], thaoTac, stStr, laiStr, kq.lai);
        }
    }

    if (trace) printf("\n");
    return kq;
}

int main(int argc, char **argv) {
    bool trace = (argc > 1 && strcmp(argv[1], "--trace") == 0);
    bool banPhim = nhapTuBanPhim();

    if (banPhim) {
        fprintf(stderr, "=== DE TAI B12: LAI LON NHAT KHI MUA BAN ===\n");
        fprintf(stderr, "Nhap so ngay n: ");
    }

    int n;
    if (scanf("%d", &n) != 1 || n < 1) {
        fprintf(stderr, "Loi: dong dau phai la so nguyen n >= 1\n");
        if (banPhim) choNhanEnter();
        return 1;
    }

    if (banPhim) {
        fprintf(stderr, "Nhap %d gia, cach nhau boi dau cach: ", n);
    }

    long long *p = new long long[n + 1];   // dung chi so 1..n cho khop voi de
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld", &p[i]) != 1) {
            fprintf(stderr, "Loi: thieu gia cua ngay %d\n", i);
            delete[] p;
            if (banPhim) choNhanEnter();
            return 1;
        }
    }

    if (banPhim) fprintf(stderr, "\n");

    KetQua kq = laiLonNhat(p, n, trace);

    if (banPhim) {
        // In het bang --trace (stdout) truoc dong nhac (stderr)
        fflush(stdout);
        fprintf(stderr, "Ket qua (lai lon nhat; ngay mua, ngay ban):\n");
    }
    printf("%lld\n", kq.lai);
    printf("%d %d\n", kq.ngayMua, kq.ngayBan);
    fflush(stdout);

    delete[] p;
    if (banPhim) choNhanEnter();
    return 0;
}
