#include "port/types.h"
struct E { char pad[0x4]; S32 v; char rest[0x18 - sizeof(int) - 0x4]; };
extern "C" E lbl_803DAF58[];
extern "C" int fn_802BA2CC(int i) { return lbl_803DAF58[i].v; }
