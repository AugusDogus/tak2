#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80143200(int);
}
extern "C" void fn_80145D28(char* p) { fn_80143200(F(int, p, 0xc)); }
