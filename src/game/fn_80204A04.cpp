#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801D59D4(int);
}
extern "C" void fn_80204A04(char* p) { fn_801D59D4(F(int, p, 0x80)); }
