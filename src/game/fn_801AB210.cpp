#include "port/types.h"
struct O { char pad[0xc]; S32 i0c; S32 pad1; S32 i14; S32 pad2; S32 i1c; S32 pad3; S32 i24; char pad4[0x74]; F32 f9c; F32 fa0; char pad5[0x38]; S32 idc; S32 ie0; };
extern "C" { extern F32 lbl_80378638[]; extern F32 lbl_8037863C[]; extern F32 lbl_80378634[]; }
extern "C" void Controller__DeriveStickDirections(O* o)
{
    if (!o->ie0) return;
    float x = o->idc ? o->f9c : lbl_80378638[0];
    if (x < lbl_8037863C[0]) o->i0c = 1;
    x = o->idc ? o->f9c : lbl_80378638[0];
    if (x > lbl_80378634[0]) o->i1c = 1;
    x = o->idc ? o->fa0 : lbl_80378638[0];
    if (x < lbl_8037863C[0]) o->i14 = 1;
    x = o->idc ? o->fa0 : lbl_80378638[0];
    if (x > lbl_80378634[0]) o->i24 = 1;
}
