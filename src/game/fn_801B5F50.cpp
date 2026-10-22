#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { char d[0xc]; };
extern "C" E* fn_801B5F50(char* p, int i, int j) { return &F(E*, p, 0x4)[i * F(int, p, 0xc) + j]; }
