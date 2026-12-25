#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int EzString__StrLen(int);
}
extern "C" int fn_802D6940(char* p) { return EzString__StrLen(F(int, p, 0x4)); }
