#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8012A150(int);
}
extern "C" void fn_8012A544(char* p) { fn_8012A150(F(int, p, 0xf0)); }
