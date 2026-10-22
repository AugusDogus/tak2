#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8025E3D0(int);
}
extern "C" int fn_8026849C(char* p) { return fn_8025E3D0(F(int, p, 0x4)); }
