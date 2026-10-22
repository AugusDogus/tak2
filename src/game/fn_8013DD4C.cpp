#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80136478(int);
}
extern "C" void fn_8013DD4C(char* p) { fn_80136478(F(int, p, 0xf0)); }
