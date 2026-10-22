#include "port/types.h"
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
typedef struct __va_list_tag {
    unsigned char gpr;
    unsigned char fpr;
    GP(char) overflow_arg_area;
    GP(char) reg_save_area;
} va_list[1];
#define va_start(AP, LAST) (__builtin_next_arg(LAST), *(AP) = *(struct __va_list_tag*)__builtin_saveregs())
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
extern char lbl_803735D0[];
void* memcpy(void*, const void*, ...);
}
static inline int NextArg(struct __va_list_tag* ap)
{
    int g = (signed char)ap->gpr;
    int v;
    if ((unsigned)(g + 1) <= 8) {
        v = *(S32*)(ap->reg_save_area + g * 4);
        ap->gpr = g + 1;
    } else if (g <= 7) {
        v = *(S32*)ap->overflow_arg_area;
        ap->gpr = 8;
        ap->overflow_arg_area += 4;
    } else {
        v = *(S32*)ap->overflow_arg_area;
        ap->overflow_arg_area += 4;
    }
    return v;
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
extern "C" char* fn_8021E898(char* ar, ...)
{
    va_list ap;
    va_start(ap, ar);
    char* p;
    if (ar) {
        int pos = F(int, ar, 0xc);
        if ((unsigned)(pos + 0x24) < F(unsigned, ar, 0x14)) {
            p = F(char*, ar, 0) + pos;
            F(int, p, 4) = F(int, ar, 0x10);
            F(int, ar, 0x10) = F(int, ar, 0xc);
            F(int, ar, 0xc) = pos + 0x24;
            F(int, p, 8) = pos + 0x24;
            F(int, p, 0xc) = F(int, ar, 0xc);
        } else
            p = 0;
        if (p) {
            F(int, p, 0x18) = 0;
            F(char*, p, 0x10) = lbl_803735D0;
            F(char*, p, 0) = ar;
            F(int, p, 0x1c) = 0;
            F(char*, p, 0x20) = F(char*, ar, 0) + F(int, ar, 0xc);
        }
    } else {
        p = (char*)operator new(0x24);
        F(int, p, 0x14) = 5;
        F(char*, p, 0x10) = lbl_803735D0;
        F(int, p, 0x20) = 0;
        F(int, p, 0) = 0;
        F(int, p, 0x1c) = 0;
        F(int, p, 0x18) = 0;
    }
    if (!p)
        return 0;
    F(int, p, 0x18) = 0;
    struct __va_list_tag ap2 = ap[0];
    int arg;
    for (;;) {
        arg = NextArg(&ap2);
        if (!arg)
            break;
        int cnt = F(int, p, 0x18);
        int cap = F(int, p, 0x1c);
        int need = cnt + 1 - cap;
        S32* slot;
        int ok;
        if (need > 0) {
            char* a2 = F(char*, p, 0);
            if (!a2) {
                int step = F(int, p, 0x14);
                int ncap = step;
                if (ncap < need) {
                    do {
                        ncap += step;
                    } while (ncap < need);
                }
                int total = cap + ncap;
                S32* nd = (S32*)operator new[](total * 4);
                ok = 0;
                if (nd) {
                    for (int i = 0; i < F(int, p, 0x1c); i++)
                        nd[i] = F(S32*, p, 0x20)[i];
                    if (F(char*, p, 0x20))
                        operator delete[](F(char*, p, 0x20));
                    F(S32*, p, 0x20) = nd;
                    F(int, p, 0x1c) = total;
                    ok = 1;
                }
            } else {
                int pos = F(int, a2, 0xc);
                int sz = need * 4;
                char* mem;
                if ((unsigned)(pos + sz) < F(unsigned, a2, 0x14))
                    mem = 0;
                else
                    mem = 0;
                if ((unsigned)(pos + sz) < F(unsigned, a2, 0x14)) {
                    F(int, a2, 0xc) = pos + sz;
                    F(int, p, 8) = pos + sz;
                    F(int, p, 0xc) = F(int, a2, 0xc);
                    mem = F(char*, a2, 0) + pos;
                }
                if (!mem)
                    ok = 0;
                else {
                    F(int, p, 0x1c) = F(int, p, 0x1c) + need;
                    ok = 1;
                }
            }
        } else
            ok = 1;
        if (!ok)
            slot = 0;
        else {
            int c = F(int, p, 0x18);
            F(int, p, 0x18) = c + 1;
            slot = F(S32*, p, 0x20) + c;
        }
        if (!slot)
            break;
        *slot = arg;
    }
    if (F(int, p, 0x18) > 0)
        return p;
    Release(p);
    return 0;
}
