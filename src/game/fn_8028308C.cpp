#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383928[];
void fn_80229490(void* p, int);
}
// Runs fn_80229490 on the object at +0x38 when its value (+0x1c) is below the limit.
extern "C" void fn_8028308C(char* o, int pa4)
{
    char* p = PORT_F(char*, o, 0x38);
    if (PORT_F(F32, p, 0x1c) < lbl_80383928[0]) fn_80229490(p, pa4);
}
