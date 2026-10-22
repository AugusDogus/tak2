#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_80136688(int, int);
}
extern "C" char* fn_8013DD70(char* p, int pa4) { return fn_80136688(F(int, p, 0xf0), pa4); }
