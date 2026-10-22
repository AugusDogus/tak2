#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80151F18(int);
}
extern "C" void fn_80152DBC(char* p) { fn_80151F18(F(int, p, 0xf0)); }
