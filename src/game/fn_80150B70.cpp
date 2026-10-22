#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8014E9A8(int);
}
extern "C" void fn_80150B70(char* p) { fn_8014E9A8(F(int, p, 0xf0)); }
