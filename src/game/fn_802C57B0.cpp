#include "port/types.h"
extern "C" { void fn_802C5830(void* o, char* buf, int a, int b); void fn_802C5B94(void* a, char* buf, int b, int c); void fn_8030BFB0(char* buf, void* a); void fn_8019517C(void* a); }
struct O { GP(void) p0; S32 p4; GP(GP(void)) p8; };
extern "C" void fn_802C57B0(O* o, int a, int b) {
    char buf[0x100];
    fn_802C5830(o, buf, a, b);
    if (o->p8) fn_802C5B94(*o->p8, buf, 1, 7);
    if (o->p0) {
        fn_8030BFB0(buf, o->p0);
        if (o->p4) fn_8019517C(o->p0);
    }
}
