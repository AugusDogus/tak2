#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80264668(int, int, float);
}
extern "C" int fn_8023DBD4(char* p, int pa4, float pf1) { return fn_80264668(F(int, p, 0x4), pa4, pf1); }
