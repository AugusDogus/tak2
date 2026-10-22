#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { F32 x, y; char rest[0x60 - 8]; };
struct P { char pad[0x15c]; E arr[4]; };
extern "C" void fn_802E1FF8(P* p, int i, float a, float b) { p->arr[i].x = a; p->arr[i].y = b; }
