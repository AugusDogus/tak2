#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
extern V lbl_803D6254;
void SceneLights__ClampColor(V* p);
void fn_802BA708(V* p);
}
extern "C" void SceneLights__SetAmbientColor(V* p)
{
    lbl_803D6254 = *p;
    SceneLights__ClampColor(&lbl_803D6254);
    V t = lbl_803D6254;
    fn_802BA708(&t);
}
