#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80283DEC(int a, char* b, S32* c, S32* d) {
    F(unsigned short, b, 0x2) &= ~1;
    *c = a;
    *d = F(int, b, 0x4);
    return 1;
}
