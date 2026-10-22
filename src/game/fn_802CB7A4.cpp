#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802CA270(void* o, void* a);
struct E { char d[0x2c]; VS8(f0) VS8(f1) VS8(f2) virtual void s24(int a); };
struct O { char pad[0x8c]; S32 v; };
extern "C" void fn_802CB7A4(char* o, S32* a) {
    if (*(S32*)(o + 0x8c) != *a) {
        int p = (int)PORT_ADDR(o + 0x3b0);
        int end = (int)PORT_ADDR(o + 0x3f4);
        do { E* e = *(GP(E)*)p; p += 4; e->s24(0); } while (p <= end);
    }
    fn_802CA270(o, a);
}
