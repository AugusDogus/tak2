#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801E5CE4(int);
}
extern "C" void Mover__Dismount(char* p) { fn_801E5CE4(F(int, p, 0xc8)); }
