#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802D64E0(int, int);
}
extern "C" int fn_802D6BB0(char* p, int pa4) { return fn_802D64E0(F(int, p, 0x4), pa4); }
