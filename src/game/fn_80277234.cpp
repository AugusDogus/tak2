#include "port/types.h"
struct C {
    U16 h0, h2;
    S32 i4, i8, ic;
    GP(char) p10;
    GP(void) p14;
    S32 i18;
};
struct P { char pad[2]; U16 h2; char pad2[0x2c - 4]; GP(C) c; };
struct N { char pad[1]; unsigned char b1; char pad2[0xc - 2]; GP(C) pc; };
extern "C" {
extern S32 lbl_804057EC;
P* fn_8027606C(N*);
void* MemAlloc(int, int);
void* memset(void*, int, unsigned);
void fn_80283E0C(void*, void*, int, void*, int, int, int);
void fn_80283FE4(void*, void*);
}
extern "C" void RenderInstance__AllocInstanceData(N* o) {
    if (!(o->b1 & 0x20)) {
        P* p = fn_8027606C(o);
        int g = lbl_804057EC;
        if (g) {
            o->pc = (C*)g;
            lbl_804057EC = 0;
        } else if (p->h2 & 0x40) {
            C* c = (C*)MemAlloc(0x1c, 8);
            *c = *p->c;
            o->pc = c;
            char* arr = (char*)MemAlloc(c->h0 * 0xe0, 8);
            c->p10 = arr;
            fn_80283E0C(arr, arr, 0, c, c->i4, c->i4, 0);
            void* t = MemAlloc(c->h2 * 8, 8);
            c->p14 = t;
            memset(t, 0, c->h2 * 8);
            fn_80283FE4(arr, c->p14);
        }
    }
}
