#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800E6894(int);
}
extern "C" void fn_800128E0(char* p) { fn_800E6894(F(int, p, 0xc8)); }
