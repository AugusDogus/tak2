// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Obj {
    char pad0[0x70];
    V3 pos;           // 0x70
    char pad7c[0x218 - 0x7c];
    S32 moving;       // 0x218
    char pad21c[0x2b8 - 0x21c];
    V3 vel;           // 0x2b8
};
// Sets component y of the position, clears it in the velocity, then flags whether the velocity is non-zero.
extern "C" void fn_802066D8(Obj* o, float f)
{
    V3& v = o->vel;
    o->pos.y = f;
    v.y = 0.0f;
    o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
}
