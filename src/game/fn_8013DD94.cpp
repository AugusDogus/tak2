#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801366C8(int, int, int, int);
}
extern "C" void fn_8013DD94(char* p, int pa4, int pa5, int pa6) { fn_801366C8(F(int, p, 0xf0), pa4, pa5, pa6); }
