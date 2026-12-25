#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801E2870(void*, int);
extern "C" void Floater__ClearMoveToPos(char* p) { fn_801E2870(F(void*, p, 0xc8), 0); }
