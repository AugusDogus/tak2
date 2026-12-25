#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
char* ts_PopActor(void* a, int b, int c);
void fn_801BDB9C(void* a, int b, float v);
}
// Reads a channel vector, a float and an int and passes them on.
extern "C" void ScriptDrawSphere(char* o, int ch)
{
    PORT_TEMP0(Vec3f, v);
    Vec3f* pv = &v;
    v.x = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    float f = ts_PopFloat(o, ch);
    int n = ts_PopInt(o, ch);
    fn_801BDB9C(pv, n, f);
}
