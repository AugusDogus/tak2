#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8029F92C(int);
}
extern "C" void fn_802F3990(char* p) { fn_8029F92C(F(int, p, 0x34)); }
