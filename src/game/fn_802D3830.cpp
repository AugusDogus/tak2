#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { F32 x, y; char rest[32 - 8]; };
struct P { char pad[0x88]; E arr[4]; };
extern "C" void fn_802D3830(P* p, int i, float a, float b) { p->arr[i & 3].x = a; p->arr[i & 3].y = b; }
