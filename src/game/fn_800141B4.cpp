#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80093B20(int);
}
extern "C" void Fighter__SetWeaponMouth(char* p) { fn_80093B20(F(int, p, 0xc8)); }
