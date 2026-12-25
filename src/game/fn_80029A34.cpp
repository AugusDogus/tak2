#include "port/types.h"
#include "math/vec.h"
struct Seg {
    Vec3f a, b;
    Seg(const Vec3f& c, float h) : a(c), b(c) { a.y = c.y + h; b.y = c.y - h; }
};
struct Hit { Vec3f pos; Vec3f normal; S32 surface; };
struct LevelInfo { char pad[0x30]; S32 ground; };
struct Actor { char pad[0x34]; Vec3f pos; Mtx33 rot; const Vec3f& Pos() const { return pos; } const Mtx33& Rot() const { return rot; } };
struct Script { char pad[0xc8]; GP(Actor) self; };
struct World { S32 f0; S32 level; };
struct Game { char pad[0x3a0]; GP(World) world; char pad3a4[0x38fc - 0x3a4]; GP(void) marks; };
extern "C" {
extern GP(Game) lbl_80404F64;
extern GP(void) lbl_80405948;              // static collision
extern GP(void) lbl_804060DC;              // terrain
extern LevelInfo lbl_80399440[];
int fn_802AB650(Script*, void*);
float fn_802AB6B8(Script*, void*);
int fn_802DD678(void*, Seg*, Hit*, int);
int fn_802FC184(void*, Seg*, Hit*, int);
void fn_80088880(void*, int, Hit*);
}

static inline void ReadVec(Script* a, void* b, Vec3f& v)
{
    v.x = fn_802AB6B8(a, b);
    v.y = fn_802AB6B8(a, b);
    v.z = fn_802AB6B8(a, b);
}

// Script (x, y, z, kind): drop a marker of the given kind (0..3) onto the ground below the point
// (x, y, z) in the caller's frame (probe from 5 above to 5 below).
extern "C" void fn_80029A34(Script* a, void* b)
{
    Vec3f off;
    ReadVec(a, b, off);
    int kind;
    switch (fn_802AB650(a, b)) {
    case 0:
    default: kind = 0; break;
    case 1: kind = 1; break;
    case 2: kind = 2; break;
    case 3: kind = 3; break;
    }
    Actor* self = a->self;
    Vec3f p = self->Pos() + off * self->Rot();
    Seg s(p, 5.0f);
    Hit hit;
    if (fn_802DD678(lbl_80405948, &s, &hit, 0) || fn_802FC184(lbl_804060DC, &s, &hit, 0) != -1) {
        if (lbl_80399440[lbl_80404F64->world->level].ground == 2) hit.pos.y += 0.1f;
        fn_80088880(lbl_80404F64->marks, kind, &hit);
    }
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=0,0x80399470=2 PPC_RET=fn_802DD678=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x803994a4=1 PPC_RET=fn_802DD678=0,fn_802FC184=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=0,0x80399470=2 PPC_RET=fn_802DD678=0,fn_802FC184=0xffffffff
