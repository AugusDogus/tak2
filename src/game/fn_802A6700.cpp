// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_803841B0[];
int fn_80281F08(void*, int);
unsigned fn_802AFE64(int);
unsigned fn_802AFEBC(int);
void fn_802B117C(void*, void*, int);
unsigned fn_802AFDA8(unsigned, int);
void fn_802AFDE8(void);
void fn_802B102C(void*, void (*)(void), int, int, unsigned, void*, void*);
}
extern "C" void fn_802A6700(char* o, int a, int b, unsigned fl, unsigned mask)
{
    if (a == 0xffff)
        return;
    unsigned t = fl & 0x30100;
    int idx;
    int m;
    if (t == 0x100) { idx = 1; m = 1; }
    else if (t == 0x10000) { idx = 2; m = 1; }
    else if (t == 0x20000) { idx = 3; m = 1; }
    else { idx = 0; m = 2; }
    int off = idx * 0x14 + 0x108;
    char* rec = o + off;
    char* slot = o + 0x158 + idx * 4;
    if (fl & 0x200)
        m = 3;
    if (fl & 0x400)
        m = 0;
    if (fl & 0x40000) {
        int v = fn_80281F08(F(void*, o, 0x168), a);
        if (F(int, rec, 0xc) == v)
            return;
    }
    F(int, rec, 0x10) = fn_80281F08(F(void*, o, 0x168), a);
    if (b == -1) {
        unsigned x = fn_802AFE64(F(int, rec, 0xc));
        float cur = (float)(unsigned)F(unsigned short, o, off);
        float q = cur / (float)x;
        unsigned y = fn_802AFEBC(F(int, rec, 0x10));
        b = (int)((float)y * q);
    }
    F(unsigned short, o, off) = (int)((float)b * lbl_803841B0[0]);
    if (b == -2)
        F(unsigned short, o, off) = fn_802AFE64(F(int, rec, 0x10)) - 1;
    if (fl & 0x4000) {
        if (F(int, rec, 0xc) == F(int, rec, 0x10))
            fl |= 0x20;
        else
            fl &= ~0x20u;
    }
    fn_802B117C(F(void*, o, 0x174), slot, 0x14);
    char* v = F(char*, rec, 0x10);
    F(unsigned, rec, 8) = fl & 0xffff;
    F(char*, rec, 0xc) = v;
    if (F(unsigned, rec, 8) & 0x10)
        mask = mask & fn_802AFDA8(F(unsigned, v, 0x18), F(int, F(char*, o, 0xc), 0xc));
    else
        mask = mask & F(unsigned, v, 0x18);
    fn_802B102C(F(void*, o, 0x174), fn_802AFDE8, 0, m, mask, rec, slot);
}
