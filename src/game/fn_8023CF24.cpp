#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void BoneChainSet__SetupAll(void*);
extern "C" void fn_8023CF24(char* p) { if (F(void*, p, 0xa0)) BoneChainSet__SetupAll(F(void*, p, 0xa0)); }
