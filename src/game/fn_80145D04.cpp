#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80143094(int);
}
extern "C" void fn_80145D04(char* p) { fn_80143094(F(int, p, 0xc)); }
