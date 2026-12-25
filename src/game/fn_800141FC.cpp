#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80093B38(int);
}
extern "C" void Fighter__SetWeaponHead(char* p) { fn_80093B38(F(int, p, 0xc8)); }
