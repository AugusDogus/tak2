#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802AB564(char*, int, int);
}
extern "C" void fn_801DAB70(char* a, int b) { fn_802AB564(a, b, F(int, F(char*, a, 0xc8), 0x36c)); }
