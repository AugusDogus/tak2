#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802AB650(int, int);
}
extern "C" int fn_801150AC(char* p, int pa4) { return fn_802AB650(F(int, p, 0x80), pa4); }
