#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800E6894(int);
}
extern "C" void Catapult__ShowWeapon(char* p) { fn_800E6894(F(int, p, 0xc8)); }
