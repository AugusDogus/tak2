// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a3=0
#include "port/types.h"
#include "math/vec.h"
struct Slot { U16 tex; U8 flags; U8 speed; };
struct Def { char pad[0x152]; U16 count; char pad154[2]; Slot slots[1]; };
struct Eff {
    U32 id;
    U32 fl;
    S32 kind;
    GP(Def) def;
    Vec3f pos;
    Vec3f vel;
    char pad28[0x54 - 0x28];
    F32 f54, f58, f5c;
    char pad60[0x84 - 0x60];
    F32 f84;
};
extern "C" {
Vec3f* fn_802926DC(Eff*);
void fn_80291E4C(Vec3f*, Vec3f*);
void fn_8028D870(int kind, int tex, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* acc, float x, float y, float z, float w,
                 int g, int flags, int id, int a, int b, int c);
}
extern "C" void fn_80291FA4(Eff* o, int idx, Vec3f* pos, Vec3f* n)
{
    if (idx >= o->def->count) return;
    if ((o->def->slots[idx].flags & 1) == 0) return;
    if (!pos) {
        if (o->f84 == 0.0f) pos = &o->pos;
        else pos = fn_802926DC(o);
    }
    Vec3f dir;
    F32 speed;
    Vec3f* pd = 0;
    F32* ps = 0;
    int fl = 0;
    switch (o->def->slots[idx].flags & 0xc0) {
    case 0:
        break;
    case 0x80:
        fl = 0x10000;
        break;
    case 0x40:
    case 0xc0: {
        dir = o->vel;
        dir.Normalize();
        speed = o->vel.Length();
        pd = &dir;
        ps = &speed;
        float s = (float)o->def->slots[idx].speed * 0.015686275f;
        switch (o->def->slots[idx].flags & 0xc0) {
        case 0x40:
            if (n) fn_80291E4C(&dir, n);
            else dir *= -1.0f;
            speed *= s;
            break;
        case 0xc0:
            speed *= s;
            break;
        }
        break;
    }
    }
    fn_8028D870(o->kind, o->def->slots[idx].tex, pos, pd, ps, 0, 0.0f, o->f54, o->f58, o->f5c, 0, fl, -1, 0, 0, 0);
}
