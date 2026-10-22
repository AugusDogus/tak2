// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BBAA8(int);
char* fn_802BC2C8(char* n, int a, int b, int c, int d);
void fn_801BADE8(void);
void fn_801BB9E0(void*);
}
static inline int Eq3(const char* a, const char* b)
{
    return F(int, a, 0) == F(int, b, 0) && F(int, a, 4) == F(int, b, 4) && F(int, a, 8) == F(int, b, 8);
}
static inline int EqRec(const char* a, const char* b)
{
    int ok = 0;
    if (Eq3(a, b)) {
        const char* a1 = a + 0xc; const char* b1 = b + 0xc;
        int e1 = 0;
        if (Eq3(a1, b1) && F(unsigned char, a1, 0xc) == F(unsigned char, b1, 0xc))
            e1 = F(int, a1, 0x10) == F(int, b1, 0x10);
        if (e1) {
            const char* a2 = a + 0x20; const char* b2 = b + 0x20;
            int e2 = 0;
            if (Eq3(a2, b2))
                e2 = F(int, a2, 0xc) == F(int, b2, 0xc);
            if (e2) {
                const char* a3 = a + 0x30; const char* b3 = b + 0x30;
                int e3 = 0;
                if (Eq3(a3, b3) && F(unsigned char, a3, 0xc) == F(unsigned char, b3, 0xc))
                    e3 = F(int, a3, 0x10) == F(int, b3, 0x10);
                if (e3) {
                    const char* a4 = a + 0x44; const char* b4 = b + 0x44;
                    int e4 = 0;
                    if (Eq3(a4, b4))
                        e4 = F(int, a4, 0xc) == F(int, b4, 0xc);
                    if (e4) {
                        const char* a5 = a + 0x54; const char* b5 = b + 0x54;
                        int e5 = 0;
                        if (Eq3(a5, b5) && F(unsigned char, a5, 0xc) == F(unsigned char, b5, 0xc))
                            e5 = F(int, a5, 0x10) == F(int, b5, 0x10);
                        if (e5) {
                            int e6 = 0;
                            if (F(int, a, 0x68) == F(int, b, 0x68))
                                e6 = F(int, a, 0x6c) == F(int, b, 0x6c);
                            if (e6)
                                ok = 1;
                        }
                    }
                }
            }
        }
    }
    return ok;
}
extern "C" char* fn_802BD1B0(char* o, int a, int b, int c, int d)
{
    fn_801BBAA8(0x20);
    char* mem = (char*)operator new(0xb18);
    char* n = fn_802BC2C8(mem, a, b, c, F(int, o, 0x38) ? d : 0);
    fn_801BADE8();
    for (char* x = F(char*, o, 0); x; x = F(char*, x, 0x400)) {
        int eq;
        if ((F(unsigned, x, 0x408) & ~0xffu) != (F(unsigned, n, 0x408) & ~0xffu))
            eq = 0;
        else {
            int cnt = F(unsigned char, x, 0x408);
            int i;
            for (i = 0; i < cnt; i++) {
                if (!EqRec(x + 0x40c + i * 0x70, n + 0x40c + i * 0x70))
                    break;
            }
            if (i < cnt)
                eq = 0;
            else
                eq = F(int, x, 0xb10) == F(int, n, 0xb10);
        }
        if (eq) {
            fn_801BB9E0(n);
            return x;
        }
    }
    char* h = F(char*, o, 0);
    if (!h) {
        F(char*, o, 4) = n;
        F(char*, o, 0) = n;
        F(int, n, 0x404) = 0;
        F(int, n, 0x400) = 0;
    } else {
        F(char*, n, 0x400) = h;
        F(int, n, 0x404) = 0;
        F(char*, F(char*, o, 0), 0x404) = n;
        F(char*, o, 0) = n;
    }
    F(int, o, 0xc) = F(int, o, 0xc) + 1;
    return n;
}
