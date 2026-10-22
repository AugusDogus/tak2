#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Res { char pad[0x10]; virtual void Dtor(int); };
extern "C" {
extern char lbl_8037FDA0[];
extern char lbl_80344EA0[];
}
static inline void Free(Res* res)
{
    char* rr = (char*)res;
    if (F(char*, rr, 0)) {
        res->Dtor(2);
        char* par = F(char*, rr, 0);
        if (F(int, rr, 0xc) == F(int, par, 0xc)) {
            int nx = F(int, rr, 4);
            F(int, par, 0x10) = nx;
            if (nx == -1)
                F(int, par, 0xc) = 0;
            else {
                char* e = F(char*, par, 0) + nx;
                int v = F(int, e, 0xc);
                F(int, par, 0xc) = v;
                F(int, e, 8) = v;
            }
        } else {
            char* e1 = F(char*, par, 0) + F(int, rr, 8);
            F(int, e1, 4) = F(int, rr, 4);
            int nx = F(int, rr, 4);
            if (nx != -1) {
                char* e2 = F(char*, par, 0) + nx;
                F(int, e2, 8) = F(int, rr, 8);
            }
        }
    } else
        res->Dtor(3);
}
extern "C" void fn_802331F0(char* o, int flags)
{
    F(char*, o, 0x10) = lbl_8037FDA0;
    char* x = o + 0x68;
    char* c = F(char*, x, 0);
    if (c && F(int, x, 0xc)) {
        if (F(int, x, 0xc) == F(int, c, 0x18)) {
            int g = (F(int, x, 0xc) & 0x7fffffff) + 1;
            F(int, c, 0x18) = g;
            if (g < 0)
                F(int, c, 0x18) = 0;
        }
    }
    F(int, x, 0xc) = 0;
    char* s = o + 0x28;
    Res* r1 = F(Res*, s, 0x14);
    if (r1)
        Free(r1);
    Res* r2 = F(Res*, s, 0x10);
    if (r2)
        Free(r2);
    Res* r3 = F(Res*, s, 0xc);
    if (r3)
        Free(r3);
    F(char*, o, 0x10) = lbl_80344EA0;
    if (flags & 1)
        delete o;
}
