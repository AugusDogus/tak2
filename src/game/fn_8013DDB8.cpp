#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80137EC0(int, int);
}
extern "C" void fn_8013DDB8(char* p, int pa4) { fn_80137EC0(F(int, p, 0xf0), pa4); }
