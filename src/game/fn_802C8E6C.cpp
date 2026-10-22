#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { F32 x, y; char rest[0x540 - 8]; };
struct P { char pad[0x6d0]; E arr[4]; };
extern "C" void fn_802C8E6C(P* p, int i, float a, float b) { p->arr[i].x = a; p->arr[i].y = b; }
