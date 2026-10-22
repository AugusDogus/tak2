#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8027506C(U16* p) { return p ? *p : 0; }
