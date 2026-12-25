#include "port/types.h"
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
struct Obj { S32 pad0; GP(Model) model; GP(Owner) owner; GP(Inst) inst; char pad10[0x34]; GP(Sim) sim; };
extern "C" {
M4* fn_802AE24C(Bone*);
void fn_8027B60C(Obj*, Vec3f*, int);
}
// Puts every vertex at its rest place: through its bone if it has one, else through the owner's matrix.
extern "C" void fn_80279F90(Obj* o)
{
    for (unsigned i = 0; i < o->model->vertCount; i++) {
        Vec3f& pos = o->inst[i].refs->Pos();
        if (o->inst[i].bone) {
            pos = o->model->Pos(i) * *fn_802AE24C(o->inst[i].bone) * o->owner->mtx;
        } else {
            pos = o->model->Pos(i) * o->owner->mtx;
            Vec3f& v = o->inst[i].vel;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
        }
        fn_8027B60C(o, &pos, i ? 1 : 0);
    }
}
