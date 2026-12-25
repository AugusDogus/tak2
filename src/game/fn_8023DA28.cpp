#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_803804C4[]; }
struct Ob { char d[0xc]; VS3(a) virtual void Set(int a, Vec3f* v); };   // vptr at +0xc, slot 3
// Sets the vector (constant, constant, constant) through the virtual.
extern "C" void CActorSoundEmitter__PlaySoundNoOffset(char* o, int a)
{
    float k = lbl_803804C4[0];
    Vec3f v(k, k, k);
    ((Ob*)o)->Set(a, &v);
}
