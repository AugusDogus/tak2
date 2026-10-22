#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
bool fn_80264638(int, int);
}
extern "C" bool fn_8023DC1C(char* p, int pa4) { return fn_80264638(F(int, p, 0x4), pa4); }
