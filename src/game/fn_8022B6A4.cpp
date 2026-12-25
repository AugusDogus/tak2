#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
extern char lbl_8037FDD0[];
extern char lbl_80344EA0[];
}
static inline void Release(char* n)
{
    if (n) {
        if (F(L*, n, 0)) {
            ((N*)n)->D(2);
            L* l = F(L*, n, 0);
            if (F(int, n, 0xc) == l->head) {
                int p = F(int, n, 4); l->tail = F(int, n, 4);
                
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
extern "C" void fn_8022B6A4(char* o, unsigned flags)
{
    F(char*, o, 0x10) = lbl_8037FDD0;
    Release(F(char*, o, 0xac));
    Release(F(char*, o, 0xa8));
    char* x = F(char*, o, 0x68);
    char* s = o + 0x68;
    if (x) {
        if (F(int, s, 0xc)) {
            if (F(int, s, 0xc) == F(int, x, 0x18)) {
                int g = (F(int, s, 0xc) & 0x7fffffff) + 1;
                F(int, x, 0x18) = g;
                if (g < 0)
                    F(int, x, 0x18) = 0;
            }
        }
    }
    F(int, s, 0xc) = 0;
    char* m = o + 0x28;
    Release(F(char*, m, 0x14));
    Release(F(char*, m, 0x10));
    Release(F(char*, m, 0xc));
    F(char*, o, 0x10) = lbl_80344EA0;
    if (flags & 1)
        delete o;
}
