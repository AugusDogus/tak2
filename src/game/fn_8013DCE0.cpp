#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80131DD0(int);
}
extern "C" void fn_8013DCE0(char* p) { fn_80131DD0(F(int, p, 0xf0)); }
