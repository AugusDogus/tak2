#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int CAvatar_StartAnimation(void*, int, int, int, int, int);
extern "C" int fn_80145DC4(char* p) { return CAvatar_StartAnimation(F(void*, p, 0x0), 0xc08, 1, 0, 0, 1); }
