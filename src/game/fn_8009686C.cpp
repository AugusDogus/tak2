// ppcdiff-run: --sane PPC_RET=fn_802AB650=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x100,0x920005e0=1,0x803C5E5C=0x100,0x803C5E60=0xff00
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x100,0x920005e0=0,0x803C5E5C=0x100,0x803C5E60=0xff00
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x200,0x920005e0=1,0x803C5E5C=0x100,0x803C5E60=0xff00
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern U32 lbl_803C5E5C[2];              // class id / mask (pickups)
void fn_802AB5A4(void*, void*, float);   // push a float result
void* fn_802AB650(void*, void*);         // pop an object argument
}
// Script command "where is": pops an object and pushes its position (x, y, z) and its squared distance from the
// script owner's position (vm +0x40); a missing object, or a collected pickup (class lbl_803C5E5C with +0x5e0
// set), pushes 0, 0, 0 and 10000.
extern "C" void fn_8009686C(char* vm, void* ctx)
{
    char* o = (char*)fn_802AB650(vm, ctx);
    if (o == 0 || ((F(U32, o, 0) & lbl_803C5E5C[1]) == lbl_803C5E5C[0] && F(S32, o, 0x5e0) != 0)) {
        fn_802AB5A4(vm, ctx, 0.0f);
        fn_802AB5A4(vm, ctx, 0.0f);
        fn_802AB5A4(vm, ctx, 0.0f);
        fn_802AB5A4(vm, ctx, 10000.0f);
        return;
    }
    float px = F(F32, o, 0x34), py = F(F32, o, 0x38), pz = F(F32, o, 0x3c);
    float dx = F(F32, vm, 0x40) - px, dy = F(F32, vm, 0x44) - py, dz = F(F32, vm, 0x48) - pz;
    float d2 = dx * dx + dy * dy + dz * dz;
    fn_802AB5A4(vm, ctx, px);
    fn_802AB5A4(vm, ctx, py);
    fn_802AB5A4(vm, ctx, pz);
    fn_802AB5A4(vm, ctx, d2);
}
