#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_800E68FC(int);
}
extern "C" void Catapult__LaunchWeapon(char* p) { fn_800E68FC(F(int, p, 0xc8)); }
