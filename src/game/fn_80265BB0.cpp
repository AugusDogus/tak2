#include "port/types.h"
struct O {
    char pad[0x28];
    GP(void) vp28;
    char pad1[4];
    GP(void) vp30;
    char pad2[0x44 - 0x34];
    F32 f44, f48, f4c, f50;
    S32 i54, i58, i5c;
};
extern "C" {
extern char lbl_80382368[];
extern char lbl_803823A8[];
extern char lbl_80381D94[];
void fn_80265AA0(O*, char*);
void fn_802C3DA8(char*, int, int, float);
void fn_801B77D8(char*, ...);
}
extern "C" O* fn_80265BB0(O* o, int a, char* name, int b, int n7, int n8, float f1, float f2, float f3, float f4, float f5) {
    fn_80265AA0(o, name);
    fn_802C3DA8((char*)o + 0x2c, a, b, f1);
    n7 = n7 * 1000;
    n8 = n8 * 1000;
    o->f44 = f2;
    o->vp30 = lbl_80382368;
    o->vp28 = lbl_803823A8;
    o->f48 = f3;
    o->f4c = f4;
    o->f50 = f5;
    o->i54 = n7;
    o->i58 = n8;
    int c = 0;
    if (n7 && n8) c = 1;
    if (c) fn_801B77D8(lbl_80381D94, name, o->i54, o->i58);
    o->i5c = 0;
    return o;
}
