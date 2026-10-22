#include "port/types.h"
struct O {
    GP(void) vp;
    char sub[0x34 - 4];
    F32 f34, f38, f3c, f40, f44;
};
extern "C" {
extern char lbl_80388CF8[];
extern F32 lbl_80385450[];
extern F32 lbl_80385454[];
extern F32 lbl_80385458[];
extern F32 lbl_8038545C[];
extern F32 lbl_80385460[];
void fn_802C68A4(char*);
void fn_802C6C60(char*, F32*);
void fn_802C6DA8(char*, float, float);
void fn_802C715C(char*, float);
void fn_802C71CC(char*, int);
void fn_802C722C(char*, int);
}
extern "C" O* fn_802D8B5C(O* o, int x, float a, float b, float c, float d, float e) {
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
        fn_802C6DA8(s, lbl_80385450[0], lbl_80385454[0]);
        fn_802C6DA8(s, lbl_80385454[0], lbl_80385458[0]);
        fn_802C6DA8(s, lbl_8038545C[0], lbl_80385450[0]);
        fn_802C6DA8(s, lbl_80385460[0], lbl_80385458[0]);
        fn_802C715C(s, lbl_80385454[0]);
        fn_802C71CC(s, 1);
        fn_802C722C(s, 1);
    }
    return o;
}
