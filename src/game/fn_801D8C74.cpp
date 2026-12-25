#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80251C28(int);
}
extern "C" void Protagonist__FinishOBBChildList(char* p) { fn_80251C28(F(int, p, 0xc8)); }
