#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Database__FixupPointerArray(char* a);
int fn_80283464(char* a, char* b, GP(char)* outA, S32* outB) {
    Database__FixupPointerArray(a);
    F(unsigned short, b, 0x2) &= ~1;
    *outA = a;
    *outB = F(int, b, 0x4);
    return 1;
}
}
