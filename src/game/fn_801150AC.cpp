#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int ts_PopInt(int, int);
}
extern "C" int fn_801150AC(char* p, int pa4) { return ts_PopInt(F(int, p, 0x80), pa4); }
