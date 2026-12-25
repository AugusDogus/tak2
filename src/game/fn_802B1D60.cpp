#include "port/types.h"
struct E { char pad[0x8]; S32 v; char rest[0xc - sizeof(int) - 0x8]; };
extern "C" E gRenderStateCache[];
extern "C" int fn_802B1D60(int i) { return gRenderStateCache[i].v; }
