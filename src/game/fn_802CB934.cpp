#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void BaseMenu__FocusPrev(char* p); }
extern "C" void fn_802CB934(char* p) { if (F(int, p, 0xc0) == 0x0) BaseMenu__FocusPrev(p); }
