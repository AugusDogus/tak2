#include "port/types.h"
struct O {
    GP(void) vp;
    char sub[0x34 - 4];
    F32 f34, f38, f3c, f40, f44;
};
extern "C" {
extern char lbl_80388CF8[];
int fn_802C68A4(char*);
void fn_802C6C60(char*, F32*);
void fn_802C6DA8(char*, float, float);
void fn_802C715C(char*, float);
void fn_802C71CC(char*, int);
void UiAnimator__Restart(char*, int);
}
extern "C" O* fn_802D8B5C(O* o, float a, float b, float c, float d, float e, int x) {
    char* s = o->sub;
    o->vp = lbl_80388CF8;
    fn_802C68A4(s);
    o->f34 = a;
    o->f38 = b;
    o->f3c = c;
    o->f40 = d;
    o->f44 = e;
    if (x) {
        fn_802C6C60(s, &o->f34);
        fn_802C6DA8(s, 0.0f, 0.5f);
        fn_802C6DA8(s, 0.5f, 1.0f);
        fn_802C6DA8(s, 1.5f, 0.0f);
        fn_802C6DA8(s, 2.5f, 1.0f);
        fn_802C715C(s, 0.5f);
        fn_802C71CC(s, 1);
        UiAnimator__Restart(s, 1);
    }
    return o;
}
