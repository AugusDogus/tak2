#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_801C0190(void*, int);
int fn_801C01E0(void*, int);
}
extern "C" int fn_801C035C(char* s, int pa4)
{
    int r;
    if (!F(void*, s, 0)) r = fn_801C01E0(F(void*, s, 4), pa4);
    else r = fn_801C0190(F(void*, s, 0), pa4);
    return r;
}
