#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AE24C=1 PPC_FEWVALS=2
// ppcdiff-plain: off random u16 loop count (up to 65535 iterations) hits the step limit at different points in the two versions; steered run below covers two iterations
// ppcdiff-run: PPC_POKE=a1+4=0x91300000,0x91300028=0x00020000,0x91300004=0x91330000,a1+0xc=0x91310000,0x91310000=0x91320000,0x91310024=0x91320000,0x91320000=0x91321000,0x91320004=1,0x91321000=0x91322000,0x91322000=0,0x9132202c=0x91323000,0x91322024=8,a1+8=0x91340000,a1+0x44=0x91350000
#include "math/vec.h"
struct M4 { F32 m[4][4]; };
static inline Vec3f operator*(const Vec3f& v, const M4& M) {
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
struct Buf { char pad0[0x24]; S32 stride; S32 pad28; GP(char) data; };
struct Mesh { GP(Buf) buf; };
struct Ref {
    GP(Mesh) mesh; S32 index;
    Vec3f& Pos() { return *(Vec3f*)(mesh->buf->data + index * mesh->buf->stride); }
};
struct Bone;
struct Vert { Vec3f pos; char padc[0xd]; U8 flags; char pad1a[2]; };
struct Model { S32 pad0; GP(Vert) verts; char pad8[0x20]; U16 vertCount; const Vec3f& Pos(int i) const { return verts[i].pos; } };
struct Inst { GP(Ref) refs; Vec3f goal; Vec3f vel; S32 pad1c; GP(Bone) bone; };
struct Owner { char pad0[0x10]; M4 mtx; };
struct Sim { char pad0[0x28]; F32 stiff; F32 damp; };
struct Obj { S32 pad0; GP(Model) model; GP(Owner) owner; GP(Inst) inst; char pad10[0x34]; GP(Sim) sim; Vec3f& Goal(int i) { return inst[i].goal; } Vec3f& Vel(int i) { return inst[i].vel; } };
extern "C" {
M4* fn_802AE24C(Bone*);
void fn_8027B60C(Obj*, Vec3f*, int);
}
// Moves the vertices without a simulation step: bone and fixed vertices go to their rest place, the others are pulled towards it.
extern "C" void fn_8027A224(Obj* o, float dt)
{
    float k, inv;
    bool active = !IsZero(dt, 1.0f);
    if (active) {
        k = o->sim->stiff / dt;
        inv = 1.0f / (dt + o->sim->damp);
    }
    for (unsigned i = 0; i < o->model->vertCount; i++) {
        Vec3f& pos = o->inst[i].refs->Pos();
        if (o->inst[i].bone) {
            pos = o->model->Pos(i) * *fn_802AE24C(o->inst[i].bone) * o->owner->mtx;
        } else if (o->model->verts[i].flags & 2) {
            pos = o->model->Pos(i) * o->owner->mtx;
        } else if (active) {
            o->inst[i].goal = (pos * o->sim->damp + o->model->Pos(i) * o->owner->mtx * dt) * inv;
            o->Vel(i) = (o->Goal(i) - pos) * k;
            pos = o->Goal(i);
        }
        fn_8027B60C(o, &pos, i ? 1 : 0);
    }
}
