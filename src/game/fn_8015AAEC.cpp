#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801187FC(void*, int, int, int, int, int);
extern "C" int fn_8015AAEC(char* p) { return fn_801187FC(F(void*, p, 0x0), 0x100, 0x0, 0, 0, 0x1); }
