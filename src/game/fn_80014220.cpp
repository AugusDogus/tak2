#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80093B44(int);
}
extern "C" void Fighter__SetWeaponSrlacTenticle(char* p) { fn_80093B44(F(int, p, 0xc8)); }
