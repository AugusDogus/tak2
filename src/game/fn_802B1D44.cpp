#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { S32 a, b, c; };
extern "C" E gRenderStateCache[];
extern "C" void fn_802B1D44(int i) { gRenderStateCache[i].c = 0x0; }
