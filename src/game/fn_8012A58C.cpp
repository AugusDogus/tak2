#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8012A158(int);
}
extern "C" void fn_8012A58C(char* p) { fn_8012A158(F(int, p, 0xf0)); }
