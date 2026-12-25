#include "port/types.h"
#include "math/vec.h"
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dist2(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return LenSq(d); }
struct M { S32 v, m; };
struct Obj { S32 id; char pad4[0x30]; Vec3f pos; char pad40[0x5a0]; S32 f5e0; };
struct Vm { char pad[0x40]; F32 x, y, z; Vec3f Pos() const { return Vec3f(x, y, z); } };
extern "C" {
extern M kClass_Pickup[];              // class id / mask (pickups)
void ts_PushFloat(Vm*, void*, float);   // push a float result
Obj* ts_PopInt(Vm*, void*);         // pop an object argument
}
// Script command "where is": pops an object and pushes its position (x, y, z) and its squared distance from the
// script owner's position (vm +0x40); a missing object, or a collected pickup (class kClass_Pickup with +0x5e0
// set), pushes 0, 0, 0 and 10000.
extern "C" void GetEnvActorPosition(Vm* vm, void* ctx)
{
    Obj* o = ts_PopInt(vm, ctx);
    if (o == 0 || ((o->id & kClass_Pickup[0].m) == kClass_Pickup[0].v && o->f5e0 != 0)) {
        ts_PushFloat(vm, ctx, 0.0f);
        ts_PushFloat(vm, ctx, 0.0f);
        ts_PushFloat(vm, ctx, 0.0f);
        ts_PushFloat(vm, ctx, 10000.0f);
        return;
    }
    Vec3f pos = o->pos;
    Vec3f& p = pos;
    float d2 = Dist2(vm->Pos(), p);
    ts_PushFloat(vm, ctx, p.x);
    ts_PushFloat(vm, ctx, p.y);
    ts_PushFloat(vm, ctx, p.z);
    ts_PushFloat(vm, ctx, d2);
}
