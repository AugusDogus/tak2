#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80119780(void*, int);
extern "C" void fn_8012E9B8(char* p) { fn_80119780(F(void*, p, 0x0), 0x1); }
