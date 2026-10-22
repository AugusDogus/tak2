#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8014E92C(int);
}
extern "C" void fn_80150B4C(char* p) { fn_8014E92C(F(int, p, 0xf0)); }
