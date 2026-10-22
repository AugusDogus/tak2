#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80239B54(void*);
extern "C" void fn_8023CF24(char* p) { if (F(void*, p, 0xa0)) fn_80239B54(F(void*, p, 0xa0)); }
