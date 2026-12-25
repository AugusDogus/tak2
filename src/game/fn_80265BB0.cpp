#include "port/types.h"
struct W { S32 x, y, z; };
struct O {
    char pad[0x28];
    GP(void) vp28;
    char pad1[4];
    GP(void) vp30;
    char pad2[0x44 - 0x34];
    F32 f44, f48, f4c, f50;
    S32 i54, i58, i5c;
    int Timed() { return i54 && i58; }
};
extern "C" {
extern char lbl_80382368[];
extern char lbl_803823A8[];
O* EnvSoundSource__Construct(O*, char*);
char* fn_802C3DA8(char*, int, W*, float);
void DebugPrintf(const char*, ...);
}
extern "C" O* fn_80265BB0(O* o, int id, char* name, W* pos, float f1, float f2, float f3, float f4, float f5, int n7, int n8) {
    EnvSoundSource__Construct(o, name);
    fn_802C3DA8((char*)o + 0x2c, id, pos, f1);
    o->vp30 = lbl_80382368;
    o->vp28 = lbl_803823A8;
    o->f44 = f2;
    o->f48 = f3;
    o->f4c = f4;
    o->f50 = f5;
    o->i54 = n7 * 1000;
    o->i58 = n8 * 1000;
    if (o->Timed()) DebugPrintf("Found a min/max trigger time for source %s [%d %d]\n", name, o->i54, o->i58);
    o->i5c = 0;
    return o;
}
