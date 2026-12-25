#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6260[];
void SceneLights__SetAmbientColor(void* p);
}
extern "C" void fn_8028B11C(void)
{
    SceneLights__SetAmbientColor(lbl_803D6260);
}
