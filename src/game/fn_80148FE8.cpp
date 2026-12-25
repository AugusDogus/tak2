#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_801150AC(int, int);
}
extern "C" int SetCamera_80148FE8(char* p, int pa4) { return fn_801150AC(F(int, p, 0x0), pa4); }
