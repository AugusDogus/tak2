#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_801438C0(int, int, int, int);
}
extern "C" int fn_80145D4C(char* p, int pa4, int pa5, int pa6) { return fn_801438C0(F(int, p, 0xc), pa4, pa5, pa6); }
