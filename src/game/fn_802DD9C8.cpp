#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x4c]; F32 f4c; F32 f50; S32 v54; S16 h58; char b[0x1a]; F32 f74; F32 f78; F32 f7c; };
extern "C" {
extern F32 lbl_80389BD4[], lbl_80389BD8[];
extern char lbl_80389B50[];
}
extern "C" void fn_802DD9C8(int u, O* o)
{
    float a = lbl_80389BD4[0];
    o->f4c = a;
    o->f50 = a;
    float b = lbl_80389BD8[0];
    o->v54 = *(S32*)lbl_80389B50;
    o->h58 = *(S16*)(lbl_80389B50 + 4);
    o->f74 = b;
    o->f7c = b;
    o->f78 = a;
}
