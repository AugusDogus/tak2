#include "port/types.h"
struct E { S32 a; S32 x; char pad[0x14]; S32 k; char pad2[0x40]; };
extern "C" E lbl_80358C2C[];
extern "C" int fn_8009B7D4(int v) { for (int i = 0; i < 0x18; i++) if (v == lbl_80358C2C[i].k) return lbl_80358C2C[i].x; return 0; }
