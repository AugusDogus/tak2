#include "port/types.h"
extern "C" { void fn_8029F968(int a); void fn_802F1F04(void* p); void fn_8029F9A0(int a); void fn_8029F92C(void* p); }
struct O { char pad[0x28]; GP(char) p28; U32 c2c; U32 c30; GP(void) p34; };
extern "C" unsigned fn_802F3688(O* o, unsigned n) {
    if (o->c30 != n) {
        if (n) fn_8029F968(0x44);
        else {
            unsigned i = 0;
            if (n < o->c2c) {
                int off = 0;
                do { i++; fn_802F1F04(o->p28 + off); off += 0x98; } while (i < o->c2c);
            }
            fn_8029F9A0(0x44);
        }
        o->c30 = n;
    }
    if (o->c30 == 0) fn_8029F92C(o->p34);
    return o->c30;
}
