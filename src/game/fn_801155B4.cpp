// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,a1+0x5bc4=0x92100000,a1+0x30=0x92200000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0/3.0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x80=0x92000000,a1+0x5bc4=0x92100000,a1+0x30=0x92200000 PPC_RETFSEQ=fn_802AB6B8=0.5/-1.0/2.0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x80=0x92000000,a1+0x5bc4=0x92100000,a1+0x30=0x92200000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
float fn_802AB6B8(void*, void*);          // pop a float argument of the script call
char* fn_8021467C(void*, int);            // camera mode object by id
void fn_800FE9B0(char* p);                // camera: re-anchor on the player
}
struct Player { char pad[0x30]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void Moved(); };
// Script "offset" on the player: pops a vector (x, y, z) from the call, rotates it into the player's frame (+0x40)
// and adds it to the position (+0x34); camera mode 10 re-anchors and the player's move hook runs.
extern "C" void fn_801155B4(char* o, void* args)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = fn_802AB6B8(F(GP(char), o, 0x80), args);
    pv->y = fn_802AB6B8(F(GP(char), o, 0x80), args);
    pv->x = fn_802AB6B8(F(GP(char), o, 0x80), args);
    F(Vec3f, o, 0x34) += *pv * F(Mtx33, o, 0x40);
    fn_800FE9B0(fn_8021467C(F(GP(char), o, 0x5bc4) + 0x70, 10));
    ((Player*)o)->Moved();
}
