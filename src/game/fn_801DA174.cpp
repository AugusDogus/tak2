#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8020B4F8(int);
}
extern "C" void Simple__ClearRotateToAngle(char* p) { fn_8020B4F8(F(int, p, 0xc8)); }
