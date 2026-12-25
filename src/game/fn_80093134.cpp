#include "port/types.h"
// ppcdiff: vfill=3 vstk=3
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=1,a1+0x78c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=1,a1+0x78c=1
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x790=0
// ppcdiff-run: --sane PPC_POKE=a1+0x790=1,a1+0x7a0=1,a1+0x78c=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_800863A8=0
#include "math/vec.h"
#include "game/vtab.h"
struct Weapon;
struct Thrower;
extern "C" {
extern F32 lbl_803D5278[];               // frame time
void fn_80084C54(Weapon* o);
Weapon* fn_800863A8(void* slots, int);
Vec3f fn_80093AB0(Thrower* s);           // muzzle position
int fn_801E5D58(Thrower*);
}
struct WeaponDef { char p0[0x3c]; F32 speed; };
struct Weapon {
    char pad[0x50];      // +0: its data (WeaponDef)
    VS1(a)
    virtual void Fire(Thrower* owner, int a, int b, Vec3f* dir, short ticks, S32* pending, Vec3f* target, float power, int normal);
};
struct Thrower {
    char p0[0x5cc];
    char slots[0x778 - 0x5cc];
    S32 anim;            // 0x778
    S32 f77c, f780, f784;
    F32 power;           // 0x788
    S32 straightUp;      // 0x78c
    S32 pending;         // 0x790
    Vec3f target;        // 0x794
    S32 aimed;           // 0x7a0
};
// Fire step of a thrower (s): with a weapon in slot 1, a pending shot is prepared (fn_80084C54) and, when aimed,
// given a direction: unit(target - muzzle), or straight up; the target itself is passed unless the weapon data's
// +0x3c is ~0. The weapon gets the owner, direction, frame time * 300 as ticks, the pending flag, target, power and
// whether it is a normal shot. A pending shot is then cleared and the animation set to 0x6a.
extern "C" void fn_80093134(Thrower* s)
{
    fn_801E5D58(s);
    Weapon* w = fn_800863A8(s->slots, 1);
    if (w) {
        PORT_TEMP0(Vec3f, dir);
        Vec3f* pt = 0;
        Vec3f* pd = 0;
        if (s->pending) {
            fn_80084C54(w);
            if (s->aimed) {
                dir = s->target - fn_80093AB0(s);
                dir.Normalize();
                pd = &dir;
                if (s->straightUp) dir.Set(0.0f, 1.0f, 0.0f);
                if (!(__builtin_fabsf(PORT_F(GP(WeaponDef), w, 0)->speed) < 1e-07f)) pt = &s->target;
            }
        }
        w->Fire(s, s->f77c, s->f780, pd, (short)(lbl_803D5278[0] * 300.0f), &s->pending, pt, s->power, s->straightUp == 0);
        if (s->pending) {
            s->anim = 0x6a;
            s->pending = 0;
        }
    }
}
