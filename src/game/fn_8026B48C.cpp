#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8026B48C(char* p, int m) {
    if (F(int, p, 0x0) & m) return 1;
    return 0;
}
