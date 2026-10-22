#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { S32 a, b, c; };
extern "C" E lbl_803DAA44[];
extern "C" void fn_802B1D44(int i) { lbl_803DAA44[i].c = 0x0; }
