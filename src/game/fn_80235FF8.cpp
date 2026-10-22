#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037FBC8[];
extern GP(char) lbl_803A81F4[];
int fn_80236488(void* o, void* a, void* b, void* h);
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
extern "C" int fn_80235FF8(char* o, char* e, char* a)
{
    Release(F(char*, a, 4));
    char* ar = F(char*, a, 0);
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
            F(char*, p, 0x10) = lbl_8037FBC8;
            F(char*, p, 0) = ar;
            F(int, p, 0x1c) = 0;
            F(char*, p, 0x20) = F(char*, ar, 0) + F(int, ar, 0xc);
        }
    } else {
        p = (char*)operator new(0x24);
        F(int, p, 0x14) = 5;
        F(char*, p, 0x10) = lbl_8037FBC8;
        F(int, p, 0x20) = 0;
        F(int, p, 0) = 0;
        F(int, p, 0x1c) = 0;
        F(int, p, 0x18) = 0;
    }
    F(char*, a, 4) = p;
    if (!p)
        return 0;
    F(int, p, 0x18) = 0;
    char* tbl = lbl_803A81F4[F(unsigned char, e, 0x1f)];
    int i14 = F(int, e, 0x14);
    int i18 = F(int, e, 0x18);
    if (fn_80236488(o, tbl + i14 * 12, tbl + i18 * 12, a)) {
        char* c = e + 0x1c;
        int idx = F(unsigned char, c, 0) | (F(unsigned char, c, 1) << 8) | (F(unsigned char, c, 2) << 16);
        tbl = lbl_803A81F4[F(unsigned char, e, 0x1f)];
        if (fn_80236488(o, tbl + F(int, e, 0x18) * 12, tbl + idx * 12, a)) {
            idx = F(unsigned char, c, 0) | (F(unsigned char, c, 1) << 8) | (F(unsigned char, c, 2) << 16);
            tbl = lbl_803A81F4[F(unsigned char, e, 0x1f)];
            if (fn_80236488(o, tbl + idx * 12, tbl + F(int, e, 0x14) * 12, a))
                return 1;
        }
    }
    Release(F(char*, a, 4));
    F(int, a, 4) = 0;
    return 0;
}
