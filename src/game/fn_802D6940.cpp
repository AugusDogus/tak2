#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802D6350(int);
}
extern "C" int fn_802D6940(char* p) { return fn_802D6350(F(int, p, 0x4)); }
