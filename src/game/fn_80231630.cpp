#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_80229490(char* p, int); }
extern "C" void fn_80231630(char* p, int pa4) { if (F(int, p, 0x0) == 2) fn_80229490(p, pa4); }
