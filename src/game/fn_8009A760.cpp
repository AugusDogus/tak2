#include "port/types.h"
struct E { S32 a; S32 id; char pad[0x58]; };
extern "C" E lbl_80358C2C[];
extern "C" int fn_8009A760(int id) { for (int i = 0; i < 0x36; i++) if (lbl_80358C2C[i].id == id) return i; return -1; }
