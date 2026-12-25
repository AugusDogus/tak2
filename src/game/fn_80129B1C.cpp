#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80130734(int);
}
extern "C" void EndProneGetup(char* p) { fn_80130734(F(int, p, 0xf0)); }
