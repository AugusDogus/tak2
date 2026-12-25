// ppcdiff-run: --sane PPC_RET=fn_802AB650=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x100,0x920005e0=1,0x803C5E5C=0x100,0x803C5E60=0xff00
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x100,0x920005e0=0,0x803C5E5C=0x100,0x803C5E60=0xff00
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x200,0x920005e0=1,0x803C5E5C=0x100,0x803C5E60=0xff00
#include "port/types.h"
#include "math/vec.h"
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dist2(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return LenSq(d); }
struct M { S32 v, m; };
struct Obj { S32 id; char pad4[0x30]; Vec3f pos; char pad40[0x5a0]; S32 f5e0; };
struct Vm { char pad[0x40]; F32 x, y, z; Vec3f Pos() const { return Vec3f(x, y, z); } };
extern "C" {
extern M lbl_803C5E5C[];              // class id / mask (pickups)
void fn_802AB5A4(Vm*, void*, float);   // push a float result
Obj* fn_802AB650(Vm*, void*);         // pop an object argument
}
// Script command "where is": pops an object and pushes its position (x, y, z) and its squared distance from the
// script owner's position (vm +0x40); a missing object, or a collected pickup (class lbl_803C5E5C with +0x5e0
// set), pushes 0, 0, 0 and 10000.
extern "C" void fn_8009686C(Vm* vm, void* ctx)
{
    Obj* o = fn_802AB650(vm, ctx);
    if (o == 0 || ((o->id & lbl_803C5E5C[0].m) == lbl_803C5E5C[0].v && o->f5e0 != 0)) {
        fn_802AB5A4(vm, ctx, 0.0f);
        fn_802AB5A4(vm, ctx, 0.0f);
        fn_802AB5A4(vm, ctx, 0.0f);
        fn_802AB5A4(vm, ctx, 10000.0f);
        return;
    }
    Vec3f pos = o->pos;
    Vec3f& p = pos;
    float d2 = Dist2(vm->Pos(), p);
    fn_802AB5A4(vm, ctx, p.x);
    fn_802AB5A4(vm, ctx, p.y);
    fn_802AB5A4(vm, ctx, p.z);
    fn_802AB5A4(vm, ctx, d2);
}
