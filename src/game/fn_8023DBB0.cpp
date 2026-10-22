#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802645D8(int, int);
}
extern "C" int fn_8023DBB0(char* p, int pa4) { return fn_802645D8(F(int, p, 0x4), pa4); }
