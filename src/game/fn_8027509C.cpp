#include "port/types.h"
struct O { GP(void) a; GP(void) b; };
extern "C" {
void* fn_80274F60(int, int, int, int);
void* fn_80275B34(void*, int);
}
extern "C" void fn_8027509C(O* o, int a, int b)
{
    void* r = fn_80274F60(0x62, b, a, 0);
    if (r) {
        o->b = fn_80275B34(r, 0);
        o->a = 0;
        return;
    }
    o->a = fn_80274F60(0x21, b, a, 0);
    if (!o->a) {
        o->a = fn_80274F60(0x20, b, a, 0);
        if (!o->a) {
            o->a = fn_80274F60(0x27, b, a, 0);
            if (!o->a) {
                r = fn_80274F60(0x22, b, a, 0);
                if (!r) r = fn_80274F60(0x23, b, a, 0);
                if (!r) r = fn_80274F60(0x28, b, a, 0);
                if (r) o->a = fn_80275B34(r, 0);
            }
        }
    }
    o->b = 0;
}
