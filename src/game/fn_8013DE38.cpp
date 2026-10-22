#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8013C9B0(int);
}
extern "C" void fn_8013DE38(char* p) { fn_8013C9B0(F(int, p, 0xf0)); }
