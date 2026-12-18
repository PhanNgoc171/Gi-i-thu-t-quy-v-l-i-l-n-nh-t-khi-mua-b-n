#include <cstdio>
#include <cstring>

#ifdef _WIN32
#include <io.h>
// Tr? v? true n?u d? li?u ðý?c nh?p t? bàn phím (không chuy?n hý?ng t? t?p)
static bool nhapTuBanPhim() { return _isatty(_fileno(stdin)) != 0; }
#else
#include <unistd.h>
static bool nhapTuBanPhim() { return isatty(fileno(stdin)) != 0; }
#endif

// Gi? c?a s? console l?i cho ngý?i dùng ð?c k?t qu?, ch? nh?n Enter.
static void choNhanEnter() {
    fprintf(stderr, "\nNhan Enter de thoat...");
    int c;
    // B? ph?n c?n l?i c?a d?ng v?a nh?p, r?i ch? ngý?i dùng nh?n Enter
    while ((c = getchar()) != '\n' && c != EOF) {}
    if (c != EOF) getchar();
}

// ---------------------------------------------------------------------------
// Ngãn x?p cài ð?t b?ng m?ng ð?ng, t? tãng g?p ðôi khi ð?y.
// Lýu s? nguyên (? bài này là ch? s? ngày).
// ---------------------------------------------------------------------------
class NganXep {
private:
    int *data;      // m?ng ch?a ph?n t?
    int soPhanTu;   // s? ph?n t? hi?n có; ð?nh là data[soPhanTu - 1]
    int sucChua;    // kích thý?c m?ng ð? c?p phát

    // C?p phát m?ng m?i g?p ðôi và chép d? li?u c? sang: O(n), nhýng
    // tính trung b?nh (amortized) m?i l?n push v?n là O(1).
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

    // Ð?y x vào ð?nh ngãn x?p: O(1) trung b?nh
    void push(int x) {
        if (soPhanTu == sucChua) moRong();
        data[soPhanTu++] = x;
    }

    // L?y ph?n t? ? ð?nh ra kh?i ngãn x?p: O(1)
    int pop() {
        return data[--soPhanTu];
    }

    // Xem ph?n t? ? ð?nh, không l?y ra: O(1)
    int top() const {
        return data[soPhanTu - 1];
    }

    // Truy c?p ph?n t? th? k tính t? ðáy (ch? dùng ð? in b?ng tr?ng thái)
    int phanTuThu(int k) const { return data[k]; }

private:
    // Không cho sao chép (tránh gi?i phóng b? nh? hai l?n)
    NganXep(const NganXep &);
    NganXep &operator=(const NganXep &);
};

// K?t qu? c?a bài toán
struct KetQua {
    long long lai;   // l?i l?n nh?t (0 n?u không giao d?ch)
    int ngayMua;     // ch? s? t? 1, -1 n?u không giao d?ch
    int ngayBan;
};

// Ghi n?i dung ngãn x?p vào buf d?ng "[gia(dNgay) gia(dNgay) ...]" t? ðáy lên ð?nh.
// Ch? dùng cho ch? ð? --trace v?i n nh?; n?u quá dài th? c?t b?t và thêm "...".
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

// ---------------------------------------------------------------------------
// Gi?i thu?t chính: O(n) th?i gian.
// p[1..n] là giá; trace = true th? in b?ng tr?ng thái sau m?i bý?c.
// ---------------------------------------------------------------------------
KetQua laiLonNhat(const long long *p, int n, bool trace) {
    KetQua kq;
    kq.lai = 0;
    kq.ngayMua = -1;
    kq.ngayBan = -1;

    // C?p s?n ð? ch?: trý?ng h?p x?u nh?t giá gi?m d?n, push c? n ngày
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
            // Giá hôm nay th?p hõn m?i ngày trý?c: ghi nh?n làm "ngày mua" ti?m nãng.
            // Dùng d?u < (không ph?i <=) ð? gi? ngày S?M nh?t khi giá b?ng nhau.
            st.push(i);
            daPush = true;
        } else {
            // Ð?nh là ngày có giá th?p nh?t trong p[1..i-1] -> th? bán hôm nay.
            laiHomNay = p[i] - p[st.top()];
            // Ch? c?p nh?t khi l?n hõn h?n -> gi? ngày bán s?m nh?t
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

    long long *p = new long long[n + 1];   // dùng ch? s? 1..n cho kh?p v?i ð?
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
        // In h?t b?ng --trace (stdout) trý?c d?ng nh?c (stderr)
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

