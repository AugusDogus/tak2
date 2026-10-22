#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800AA4F0(int);
}
extern "C" void fn_8001B260(char* p) { fn_800AA4F0(F(int, p, 0xc8)); }
