#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* lbl_80406068; int fn_8026FD28(char* a, int b, int c); int fn_8027144C(char* g, int a, int b); }
extern "C" int Frustum__TestAABBCurrent(int a, int flag) {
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
    int r; char* g2 = lbl_80406068; if (fn_8026FD28(F(char*, g2, 0x1c8), a, 0)) r = fn_8027144C(lbl_80406068, a, 0); else r = 0; return r;
}
