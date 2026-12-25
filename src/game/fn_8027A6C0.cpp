#include "port/types.h"
#include "math/vec.h"
struct M4 { F32 m[4][4]; };
static inline Vec3f operator*(const Vec3f& v, const M4& M) {
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
static inline void Zero(Vec3f& v) { v.Set(0.0f, 0.0f, 0.0f); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
struct Buf { char pad0[0x24]; S32 stride; S32 pad28; GP(char) data; };
struct Mesh { GP(Buf) buf; };
struct Ref {
    GP(Mesh) mesh; S32 index;
    Vec3f& Pos() { return *(Vec3f*)(mesh->buf->data + index * mesh->buf->stride); }
};
struct Bone;
struct Vert { Vec3f pos; char padc[0xd]; U8 flags; char pad1a[2]; };   // flags & 2: fixed vertex
struct Edge { U16 a, b; };
struct Model {
    S32 pad0;
    GP(Vert) verts;
    GP(Edge) edges;
    char padc[0x1c];
    U16 vertCount, edgeCount, triCount, quadCount, pointCount, pad32, pad34, root;
    const Vec3f& Pos(int i) const { return verts[i].pos; }
};
struct Inst { GP(Ref) refs; Vec3f goal; Vec3f vel; S32 pad1c; GP(Bone) bone; };
struct Owner { char pad0[0x10]; M4 mtx; };
struct Sim { char pad0[0x24]; F32 rate; F32 stiff; F32 damp; Vec3f gravity; F32 drag; };
struct Collider { S32 kind; };
struct Colliders {
    S32 cur, count, pad8;
    GP(GP(Collider)) list;
    Collider* Find() {
        for (; cur < count; cur++)
            if (list[cur]->kind == 2) return list[cur];
        return 0;
    }
    Collider* First() { cur = 0; return Find(); }
    Collider* Next() { cur++; return Find(); }
};
struct Obj {
    S32 pad0;
    GP(Model) model;
    GP(Owner) owner;
    GP(Inst) inst;
    char pad10[0xc];
    GP(F32) lengths;    // squared rest length of each edge
    char pad20[0x20];
    GP(Colliders) colliders;
    GP(Sim) sim;
    Vec3f& Goal(int i) { return inst[i].goal; }
    Vec3f& Vel(int i) { return inst[i].vel; }
};
extern "C" {
M4* fn_802AE24C(Bone*);
void fn_8027B60C(Obj*, Vec3f*, int);
extern const U8 lbl_804070FD, lbl_804070FE, lbl_804070FF, lbl_80407100;   // mask bits: gravity, wind, collisions, push along the normal
void fn_80287EC4(Vec3f*, Vec3f*, int);
void fn_8027CBAC(Obj*, Collider*, int, int);
void fn_8027EB54(Obj*, Collider*, int, int);
void fn_8027F898(Obj*, Collider*, int, int);
}
// One step of the cloth simulation: wind and gravity as forces, spring relaxation of the edges, collisions, new speeds and bounds.
extern "C" void fn_8027A6C0(Obj* o, float dt, unsigned mask)
{
    Vec3f move;
    Zero(move);
    float drag = 0.0f;
    float inv;
    unsigned i;
    bool active = !IsZero(dt, 1.0f);
    if (active) {
        inv = 1.0f / dt;
        if (lbl_804070FE & mask) {
            Vec3f p = o->inst[o->model->root].refs->Pos();
            fn_80287EC4(&p, &move, 0x20);
            o->inst[o->model->root].refs->Pos() = p;
            move *= inv;
            drag = o->sim->drag * (move - o->Vel(o->model->root)).Length();
        }
    }
    for (i = 0; i < o->model->vertCount; i++) {
        if (o->inst[i].bone) {
            o->inst[i].refs->Pos() = o->model->Pos(i) * *fn_802AE24C(o->inst[i].bone) * o->owner->mtx;
        } else if (o->model->verts[i].flags & 2) {
            o->inst[i].refs->Pos() = o->model->Pos(i) * o->owner->mtx;
        } else {
            Zero(o->inst[i].goal);
            if (lbl_804070FE & mask) o->Goal(i) = (move - o->inst[i].vel) * drag;
            if (lbl_804070FD & mask) o->Goal(i) += o->sim->gravity;
            o->Goal(i) = o->inst[i].vel + o->inst[i].goal * dt;
            o->Goal(i) *= dt;
            o->Goal(i) += o->inst[i].refs->Pos();
        }
    }
    float len;
    int n = (int)(o->sim->rate * dt) + 1;
    Vec3f d;
    for (int step = 0; step < n; step++) {
        for (i = 0; i < o->model->edgeCount; i++) {
            int a = o->model->edges[i].a;
            int b = o->model->edges[i].b;
            if (o->model->verts[a].flags & 2) {
                d = o->Goal(b) - o->inst[a].refs->Pos();
                len = LenSq(d);
                d *= (len - o->lengths[i]) / (len + o->lengths[i]);
                o->Goal(b) -= d;
            } else if (o->model->verts[b].flags & 2) {
                d = o->inst[b].refs->Pos() - o->Goal(a);
                len = LenSq(d);
                d *= (len - o->lengths[i]) / (len + o->lengths[i]);
                o->Goal(a) += d;
            } else {
                d = o->Goal(b) - o->Goal(a);
                len = LenSq(d);
                d *= (len - o->lengths[i]) * 0.5f / (len + o->lengths[i]);
                o->Goal(a) += d;
                o->Goal(b) -= d;
            }
        }
        if (lbl_804070FF & mask) {
            int alongNormal = (lbl_80407100 & mask) ? 1 : 0;
            if (o->colliders) {
                for (Collider* c = o->colliders->First(); c; c = o->colliders->Next()) {
                    for (i = 0; i < o->model->triCount; i++) fn_8027CBAC(o, c, i, alongNormal);
                    for (i = 0; i < o->model->quadCount; i++) fn_8027EB54(o, c, i, alongNormal);
                    for (i = 0; i < o->model->pointCount; i++) fn_8027F898(o, c, i, alongNormal);
                }
            }
        }
    }
    if (active) {
        float k = inv * o->sim->stiff;
        for (i = 0; i < o->model->vertCount; i++) {
            Vec3f& pos = o->inst[i].refs->Pos();
            if (!(o->model->verts[i].flags & 2)) {
                o->inst[i].vel = (o->inst[i].goal - pos) * k;
                pos = o->Goal(i);
            }
            fn_8027B60C(o, &pos, i ? 1 : 0);
        }
    } else {
        fn_8027B60C(o, &o->inst[0].refs->Pos(), 0);
        for (i = 1; i < o->model->vertCount; i++) fn_8027B60C(o, &o->inst[i].refs->Pos(), 1);
    }
}
