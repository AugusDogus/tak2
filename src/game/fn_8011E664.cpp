#include "port/types.h"
extern "C" int fn_801150AC(char*, int);
extern "C" void WeaponEnableCollision(char* p, int pa4) { PORT_F(S32, p, 0x3d4) = fn_801150AC(PORT_F(GP(char), p, 0x3e0), pa4) != 0; }
