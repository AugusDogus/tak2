#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802007D0(int);
}
extern "C" void fn_801DE7FC(char* p) { fn_802007D0(F(int, p, 0xc8)); }
