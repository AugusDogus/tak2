#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_802A0210(Vec3f* o, float a, float b, float c, float d)
{
    o->Set(a * 0.001953125f, b * 0.002232143f, 0.0f); o++;
    o->Set((a + c) * 0.001953125f, b * 0.002232143f, 0.0f); o++;
    o->Set((a + c) * 0.001953125f, (b + d) * 0.002232143f, 0.0f); o++;
    o->Set(a * 0.001953125f, (b + d) * 0.002232143f, 0.0f);
}
