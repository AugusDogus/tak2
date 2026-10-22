// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* lbl_80406068; int fn_8026FD28(char* a, int b, int c); int fn_80270DF8(char* g, int a, int b, int c); int fn_8027144C(char* g, int a, int b); }
extern "C" int fn_80271FC4(int a, int b, char* out, int c, int flag) {
    if (flag) {
        F(char, lbl_80406068, 0x1cc) = 1;
        char* g = lbl_80406068;
        F(int, g, 0x1d0) = 0;
        F(char*, g, 0x1c8) = g + 0x1a8;
    } else {
        F(char, lbl_80406068, 0x1cc) = flag;
        char* g = lbl_80406068;
        int t = F(int, g, 0x1c0);
        F(char*, g, 0x1c8) = g + 0x190;
        F(int, g, 0x1d0) = t;
    }
    char* g2 = lbl_80406068;
    if (fn_8026FD28(F(char*, g2, 0x1c8), b, 0)) {
        if (out) *out = 0;
        int r = fn_80270DF8(lbl_80406068, a, 0, c);
        if (r) {
            if (r == 1) return 1;
            return fn_8027144C(lbl_80406068, b, 0);
        }
    }
    return 0;
}
