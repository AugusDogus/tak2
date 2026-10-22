#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80146D00(char*, int);
}
extern "C" void fn_801309CC(char* a) { fn_80146D00(F(char*, a, 0x0) + 0x115c, 15); }
