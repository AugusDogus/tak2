#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "game/vtab.h"
struct XB { char pad[0x20]; S32 i20; char pad2[4]; virtual ~XB(); };
struct XD : XB { GP(void) p2c; };
struct OB { char pad[0x60]; VS8(a) VS8(b) VS8(c) VS8(d) VS1(e) virtual int S33(); virtual int S34(); VS1(f) virtual int S36(); };
struct O : OB { char pad2[0x384 - 0x64]; GP(XB) p384; };
extern "C" {
void fn_801C04B8(char*, int, int, int);
void* __builtin_new(unsigned);
XB* fn_80263604(void*, int, char*, int);
XB* fn_802630E8(void*, char*, int);
}
extern "C" XB* fn_80261A90(O* o, int a, int unused, int b, int c) {
    char buf[0x100];
    XB* x;
    if (c) {
        int v1 = o->S36();
        int v2 = o->S33();
        fn_801C04B8(buf, v1, a, v2);
        o->p384 = x = fn_80263604(__builtin_new(0x1dc), a, buf, b);
        ((XD*)x)->p2c = o;
    } else {
        int v1 = o->S36();
        int v2 = o->S34();
        fn_801C04B8(buf, v1, a, v2);
        x = fn_802630E8(__builtin_new(0x58), buf, b);
    }
    int z = x->i20;
    if (!z) {
        if (x) delete x;
        if (c) o->p384 = (XB*)z;
        return 0;
    }
    return x;
}
