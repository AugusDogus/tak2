#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802D6458(int, int);
}
extern "C" int fn_802D6B28(char* p, int pa4) { return fn_802D6458(F(int, p, 0x4), pa4); }
