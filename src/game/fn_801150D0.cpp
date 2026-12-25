#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float ts_PopFloat(int, int);
}
extern "C" float fn_801150D0(char* p, int pa4) { return ts_PopFloat(F(int, p, 0x80), pa4); }
