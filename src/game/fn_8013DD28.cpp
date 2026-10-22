#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80135FC0(int);
}
extern "C" void fn_8013DD28(char* p) { fn_80135FC0(F(int, p, 0xf0)); }
