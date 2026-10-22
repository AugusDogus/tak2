#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80275A18(void*);
extern "C" int fn_802835E4(void* a, char* b, GP(void)* c, S32* d) {
    fn_80275A18(a);
    *c = a;
    *d = F(int, b, 0x4);
    return 1;
}
