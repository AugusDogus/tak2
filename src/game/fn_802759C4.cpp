#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80275A18(char* a);
int fn_802759C4(char* a, char* b, GP(char)* outA, S32* outB) {
    fn_80275A18(a);
    F(unsigned short, b, 0x2) &= ~1;
    *outA = a;
    *outB = F(int, b, 0x4);
    return 1;
}
}
