#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80119790(char* p, int m) {
    if (F(int, p, 0x218) & m) return 1;
    return 0;
}
