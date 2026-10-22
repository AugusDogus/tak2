#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8029F8BC(void*, int);
extern "C" void fn_800F3308(char* p) { fn_8029F8BC(F(void*, p, 0x10), 0); }
