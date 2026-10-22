#include "port/types.h"
extern "C" { void fn_802C571C(void* o, const char* f, ...); void fn_8030BEF8(void* p); void fn_802C5930(void* p); extern char lbl_80384EA0[]; }
struct O { GP(void) a; S32 pad; GP(void) b; };
extern "C" void fn_802C56B4(O* o) {
    fn_802C571C(o, lbl_80384EA0);
    if (o->a) { fn_8030BEF8(o->a); o->a = 0; }
    if (o->b) { fn_802C5930(o->b); o->b = 0; }
}
