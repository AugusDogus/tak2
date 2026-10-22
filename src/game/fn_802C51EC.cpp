#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802C51EC(GP(S32)* a, GP(S32)* b) { return **a - **b; }
