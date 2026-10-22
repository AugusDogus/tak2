#include "port/types.h"
struct O { char pad[0x37c]; S32 cur; F32 f; char pad2[4]; char tmr[1]; };
extern "C" {
void fn_80310B14(void*, void*);
void fn_8031399C(void*);
void fn_80261F2C(O*);
void fn_80313930(void*);
void fn_8026155C(void);
}
extern "C" int fn_80261DF0(O* o, int a, float f)
{
    o->f = f;
    int cur = o->cur;
    if (cur != a) {
        if (cur) {
            fn_80310B14(0, 0);
            fn_8031399C(o->tmr);
        }
        o->cur = a;
        if (!a) return 1;
        fn_80261F2C(o);
        fn_80313930(o->tmr);
        fn_80310B14((void*)fn_8026155C, o->tmr);
    }
    return 1;
}
