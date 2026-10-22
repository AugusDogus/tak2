#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Sub { char d[0x198]; virtual ~Sub(); };

extern "C" void fn_80058790(char* w) {
    delete F(Sub*, w, 0x6cf08);
    F(Sub*, w, 0x6cf08) = 0;
}
