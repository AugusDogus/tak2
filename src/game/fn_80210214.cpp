#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
extern GP(char) lbl_80405750;
extern S32 lbl_80405FB0;
extern char lbl_803D5610[];
extern S32 lbl_803C5C9C[];
extern const F32 lbl_8037EEF8[];
extern const F32 lbl_8037EEFC[];
extern S32 lbl_80405BBC, lbl_80405BC8, lbl_80405BEC, lbl_80405BF4;
extern S32 lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FD8, lbl_80406FC0, lbl_80406FCC;
extern char lbl_80344E68[], lbl_80384B70[], lbl_80344E50[];
void fn_802101E8(void);
void fn_8030C4FC(void (*)(void));
void fn_8021D378(void*, void*, void*, void*);
}
static inline void Release(char* n)
{
    if (n) {
        if (F(L*, n, 0)) {
            ((N*)n)->D(2);
            L* l = F(L*, n, 0);
            if (F(int, n, 0xc) == l->head) {
                l->tail = F(int, n, 4);
                int p = F(int, n, 4);
                if (p == -1)
                    l->head = 0;
                else {
                    char* t = l->base + p;
                    int h = F(int, t, 0xc);
                    l->head = h;
                    F(int, t, 8) = h;
                }
            } else {
                char* t = l->base + F(int, n, 8);
                F(int, t, 4) = F(int, n, 4);
                if (F(int, n, 4) != -1)
                    F(int, l->base + F(int, n, 4), 8) = F(int, n, 8);
            }
        } else
            ((N*)n)->D(3);
    }
}
extern "C" int fn_80210214(F32* a, F32* b)
{
    char* S = lbl_80405750 + 4;
    char* t = F(char*, S, 0x30);
    int s8 = F(int, S, 8);
    F(int, S, 0xc) = F(int, t, 0xc);
    int t10 = F(int, t, 0x10);
    F(int, S, 0x14) = s8;
    F(int, S, 0x10) = t10;
    int flag = lbl_80405FB0;
    char* R = lbl_803D5610;
    if (flag == 0) {
        int c0 = lbl_803C5C9C[0], c1 = lbl_803C5C9C[1], c2 = lbl_803C5C9C[2], c3 = lbl_803C5C9C[3];
        float f0 = lbl_8037EEF8[0];
        float f13 = lbl_8037EEFC[0];
        int r5 = lbl_80405BBC;
        int r4 = r5 | lbl_80405BC8;
        F(int, R, 0) = c0;
        F(int, R, 0x58) = -1;
        F(int, R, 0x14) = lbl_80405BEC;
        F(char*, R, 0x38) = lbl_80344E68;
        F(char*, R, 0x30) = lbl_80384B70;
        F(int, R, 4) = c1;
        F(int, R, 8) = c2;
        F(int, R, 0xc) = c3;
        F(int, R, 0x10) = r4;
        F(float, R, 0x68) = f0;
        F(int, R, 0x18) = r5;
        F(int, R, 0x1c) = r5;
        F(int, R, 0x20) = r5;
        F(int, R, 0x48) = flag;
        F(int, R, 0x4c) = flag;
        F(int, R, 0x50) = flag;
        F(int, R, 0x54) = flag;
        F(int, R, 0x40) = flag;
        F(int, R, 0x44) = flag;
        F(int, R, 0x5c) = 1;
        F(float, R, 0x60) = f0;
        F(float, R, 0x64) = f0;
        F(float, R, 0x6c) = f13;
        F(float, R, 0x70) = f0;
        F(float, R, 0x74) = f0;
        int v = lbl_80406FBC & lbl_80406FD4;
        v = v & ~lbl_80406FD0;
        v = v | (lbl_80406FAC & lbl_80406FD0);
        v = v & ~lbl_80406FD8;
        v = v | (lbl_80406FC0 & lbl_80406FD8);
        F(int, R, 0x28) = flag;
        F(float, R, 0x7c) = f0;
        F(float, R, 0x80) = f13;
        F(int, R, 0x78) = v;
        F(int, R, 0x34) = 1;
        F(char*, R, 0x3c) = R + 0x5c;
        lbl_80405FB0 = 1;
        F(int, R, 0x8c) = flag;
        F(char*, R, 0x2c) = R + 0x5c;
        F(int, R, 0x24) = flag;
        fn_8030C4FC(fn_802101E8);
    }
    R = lbl_803D5610;
    F(int, R, 0x14) = lbl_80405BF4;
    int m = lbl_80406FD8;
    int cc = lbl_80406FCC & m;
    F(float, R, 0x60) = a[0];
    F(float, R, 0x68) = a[2];
    F(float, R, 0x64) = a[1];
    char* G = lbl_80405750;
    float d0 = b[0] - a[0];
    float d1 = b[1] - a[1];
    float d2 = b[2] - a[2];
    int old = F(int, R, 0x78);
    F(float, R, 0x74) = d2;
    F(int, R, 0x78) = (old & ~m) | cc;
    F(float, R, 0x6c) = d0;
    F(float, R, 0x70) = d1;
    char* sp = G + 4;
    char* p;
    if (sp) {
        int pos = F(int, sp, 0xc);
        if ((unsigned)(pos + 0x18) < F(unsigned, sp, 0x14)) {
            p = F(char*, G, 4) + pos;
            F(int, p, 4) = F(int, sp, 0x10);
            F(int, sp, 0x10) = F(int, sp, 0xc);
            F(int, sp, 0xc) = pos + 0x18;
            F(int, p, 8) = pos + 0x18;
            F(int, p, 0xc) = F(int, sp, 0xc);
        } else
            p = 0;
        if (p) {
            F(int, p, 0x14) = 0;
            F(char*, p, 0x10) = lbl_80344E50;
            F(char*, p, 0) = sp;
        }
    } else {
        p = (char*)operator new(0x18);
        F(char*, p, 0) = sp;
        F(char*, p, 0x14) = sp;
        F(char*, p, 0x10) = lbl_80344E50;
    }
    if (!p)
        return 0;
    fn_8021D378(G, p, sp, R);
    if (F(int, p, 0x14) == 0) {
        Release(p);
        p = 0;
    }
    return p != 0;
}
