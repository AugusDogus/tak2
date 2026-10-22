#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80146D00(char*, int);
}
extern "C" int fn_801308D8(char* a) { return fn_80146D00(F(char*, a, 0x0) + 0x115c, 11); }
