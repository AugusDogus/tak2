#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80131CCC(int);
}
extern "C" void fn_8013DCBC(char* p) { fn_80131CCC(F(int, p, 0xf0)); }
