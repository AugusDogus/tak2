#include "port/types.h"
extern "C" { void fn_8029B3C8(void* p, int a); void fn_80272B20(void* p); void fn_80275DF0(void* p); void fn_801BBA44(void* p); }
struct Ob { virtual ~Ob(); };
struct O { S32 pad; S32 n; char pad2[4]; GP(char) arr; };
extern "C" void fn_802801E8(O* o, int a) {
    int i = 0;
    if (i < o->n) {
        int off = 0;
        do {
            fn_8029B3C8(o->arr + off, 0);
            fn_80272B20(off + o->arr);
            fn_80275DF0(off + o->arr);
            delete *(GP(char)*)(off + o->arr + 0x94);
            Ob* x = *(GP(Ob)*)(off + o->arr + 0x78);
            if (x) delete x;
            i++;
            off += 0xb0;
        } while (i < o->n);
    }
    if (o->arr) fn_801BBA44(o->arr);
    if (a & 1) delete o;
}
