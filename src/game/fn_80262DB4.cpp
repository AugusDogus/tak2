#include "port/types.h"
extern "C" { extern char lbl_80382070[]; extern char lbl_803826B8[]; extern char lbl_80404C9C[]; extern char lbl_80404C60[]; void AISetStreamVolLeft(int v); void AISetStreamVolRight(int v); void AISetStreamPlayState(int v); int DVDCancel(void* b); int DVDClose(void* b); void DVDCancelStreamAsync(void* b, int a); }
struct O { char pad[0x28]; GP(char) vt; S32 c2c; char pad2[8]; S32 c38; char pad3[4]; S32 c40; };
extern "C" void DvdStream__Destroy(O* o, int a) {
    o->vt = lbl_80382070;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    if (o->c40) DVDCancel(lbl_80404C9C);
    if (o->c38) { DVDCancel(lbl_80404C60); DVDCancelStreamAsync(lbl_80404C60, 0); }
    if (o->c2c) DVDClose(lbl_80404C60);
    o->vt = lbl_803826B8;
    if (a & 1) delete o;
}
