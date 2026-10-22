#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8012A154(int);
}
extern "C" void fn_8012A568(char* p) { fn_8012A154(F(int, p, 0xf0)); }
