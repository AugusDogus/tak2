#include "port/types.h"
extern "C" { void fn_802B0424(void* a, void* b, int d, int e); void fn_802AD030(void* a, void* n, void* b, int c, int d, int e); void fn_802AD2A8(void* n); void fn_802AD8FC(void* n); }
struct Nd { char pad[0x40]; char b40[0x84]; GP(void) c4; char pad2[0xc]; GP(void) d4; };
struct Ent { S32 a; GP(Nd) first; };
struct B { char pad[0x14]; GP(Ent) tbl; };
extern "C" void fn_802B0BC4(void* a, B* b, int c, int d, int e) {
    fn_802B0424(a, b, d, e);
    char* q = (char*)(d << 3);
    q += (int)b->tbl;
    Nd* n = *(GP(Nd)*)(q + 4);
    while (n) {
        if (n->d4) {
            fn_802AD030(n->d4, n, n->b40, c, !!(e & 0x10), 0);
            fn_802AD2A8(n);
        } else fn_802AD8FC(n);
        n = (Nd*)n->c4;
    }
}
