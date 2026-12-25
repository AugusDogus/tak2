#include "port/types.h"
struct Tex { S32 v; S32 a, b; };
struct E { S32 a, v, c, d; Tex t; S32 f; };
extern "C" E lbl_803A0E18[];
extern "C" Tex* fn_800AA4A0(char* p) { int i = PORT_F(S32, p, 0x4ec); if (lbl_803A0E18[i].t.v == -1) return PORT_F(GP(Tex), p, 0x4f4); return &lbl_803A0E18[i].t; }
