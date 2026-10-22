#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801380B4(int);
}
extern "C" void fn_8013DE14(char* p) { fn_801380B4(F(int, p, 0xf0)); }
