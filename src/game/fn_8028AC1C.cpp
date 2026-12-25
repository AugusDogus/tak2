#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
void fn_802BA708(V* p);
void fn_8028ACC8(float f);
}
extern "C" void SceneLights__ApplyAmbient(V* p, float f)
{
    V t = *p;
    fn_802BA708(&t);
    fn_8028ACC8(f);
}
