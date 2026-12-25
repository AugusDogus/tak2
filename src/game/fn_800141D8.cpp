#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80093B2C(int);
}
extern "C" void Fighter__SetWeaponJaw(char* p) { fn_80093B2C(F(int, p, 0xc8)); }
