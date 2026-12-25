// Returns a point in front of the object, offset sideways by the stick or by the left/right buttons, in world space.
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Dirs { char pad[8]; S32 left; char padc[0xc]; S32 right; };
struct Pad {
    char pad[4];
    Dirs dirs;
    char pad20[0x9c - 0x20];
    F32 x, y;
    char pada4[0xdc - 0xa4];
    S32 analog;
    float X() { if (analog) return x; return 0.0f; }
};
struct PadMgr { VS8(a) VS2(b) virtual Pad* Get(int i); };   // slot 10
struct Obj { char pad[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x580 - 0x64]; S32 player; };
extern "C" { extern GP(PadMgr) lbl_804055C4; }
extern "C" Vec3f fn_801E890C(Obj* o, float f)
{
    Pad* p = lbl_804055C4->Get(o->player);
    Vec3f d(-p->X() * f, 0.0f, 1.0f);
    Dirs* q = &p->dirs;
    if (q->left) d.x = f;
    if (q->right) d.x = -f;
    const Vec3f& P = o->pos;
    const Mtx33& M = o->rot;
    Vec3f r;
    r = d * M + P;
    return r;
}
