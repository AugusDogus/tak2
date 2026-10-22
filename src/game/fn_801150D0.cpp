#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float fn_802AB6B8(int, int);
}
extern "C" float fn_801150D0(char* p, int pa4) { return fn_802AB6B8(F(int, p, 0x80), pa4); }
