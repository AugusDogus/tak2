#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80093CFC(void*);
extern "C" void fn_8007FF94(char* p) { if (F(void*, p, 0x3dc)) fn_80093CFC(F(void*, p, 0x3dc)); }
