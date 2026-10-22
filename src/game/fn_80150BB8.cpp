#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8014F670(int);
}
extern "C" void fn_80150BB8(char* p) { fn_8014F670(F(int, p, 0xf0)); }
