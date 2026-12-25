#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=0,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=0,0x921000dc=1 PPC_RET=fn_8024E5AC=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=0,0x921000dc=1 PPC_RET=fn_8024E5AC=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=2,0x92100004=1,0x92100070=0,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=1,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=1,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=-1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=4
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=6
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=8
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=3,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=7
#include "math/vec.h"
struct Link { char pad[0x28]; Vec3f pos; };
struct State { S32 f0; S32 flags; char pad[0x68 - 8]; F32 size; };
struct Box { char pad[0x10]; Vec3f ext; char pad1[4]; GP(Mtx33) rot; GP(Vec3f) pos; };
extern "C" {
extern S32 lbl_80407058;   // state flag mask: simulated
extern S32 lbl_80407054;   // state flag mask: pinned
extern S32 lbl_80407068;   // state flag mask: no collision
extern Vec3f lbl_803D575C;
}
struct Chain {
    char pad0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    char pad10[8];
    F32 scale;            // 0x18
    char pad1c[0x3c - 0x1c];
    GP(State) states;     // 0x3c
    char pad40[0x30];
    S32 hit;              // 0x70
    int Collides(int i) const {
        int f = states[i].flags;
        int r = 0;
        if ((f & lbl_80407058) || !(f & lbl_80407054)) {
            if (!(f & lbl_80407068)) r = 1;
        }
        return r;
    }
};
extern "C" {
void fn_8024E238(Chain*, Box*, Vec3f*, Vec3f*, Vec3f*, float);   // in a3=3 a4=3 out a5=3
int fn_8024E5AC(Chain*, Vec3f*, Vec3f*);       // in a2=3 a3=3
int fn_8024E620(Chain*, Vec3f*, Vec3f*);       // in a2=3 a3=3
void fn_8024E710(Chain*, int, Box*, Vec3f*, Vec3f*, Vec3f*);   // in a4=3 a5=3 a6=3
void fn_8024E380(Chain*, Box*, int, Vec3f*, Vec3f*, Vec3f*, Vec3f*);   // out a4=3 a5=3 a6=3 a7=3
int fn_8024DE20(Chain*, Box*, Vec3f*, Vec3f*, Vec3f*, F32*, Vec3f*);   // in a3=3 a4=3 a5=3 out a6=3 a7=3
}
static inline Vec3f InvMul(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetX(Vec3f& v, float k) { v.x = k; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
// Collides link idx of a chain with a box. The previous link in the space of the box is kept in lbl_803D575C from the
// last call; when both links collide the segment between them is pushed out, else only the end point.
extern "C" void fn_8024D6EC(Chain* o, int idx, Box* box)
{
    if (!o->Collides(idx - 1)) {
        if (!o->Collides(idx)) return;
        if (idx == o->count - 1 || !o->Collides(idx + 1)) {
            PORT_TEMP0(Vec3f, ext);
            fn_8024E238(o, box, &o->links[idx].pos, &lbl_803D575C, &ext, o->scale * o->states[idx].size);
            if (fn_8024E5AC(o, &lbl_803D575C, &ext)) {
                int side = fn_8024E620(o, &lbl_803D575C, &ext);
                fn_8024E710(o, side, box, &lbl_803D575C, &ext, &o->links[idx].pos);
                o->hit = 1;
            }
        } else {
            lbl_803D575C = InvMul(o->links[idx].pos - *box->pos, *box->rot);
        }
        return;
    }
    if (!o->Collides(idx)) return;
    PORT_TEMP0(Vec3f, p);
    PORT_TEMP0(Vec3f, mid);
    PORT_TEMP0(Vec3f, half);
    PORT_TEMP0(Vec3f, ext);
    PORT_TEMP0(Vec3f, push);
    PORT_TEMP0(F32, depth);
    fn_8024E380(o, box, idx, &p, &mid, &half, &ext);
    switch (fn_8024DE20(o, box, &mid, &half, &ext, &depth, &push)) {
    case 0:
        lbl_803D575C = p;
        return;
    case 1:
        if (X(lbl_803D575C) < ext.x) SetX(lbl_803D575C, ext.x);
        if (X(p) < ext.x) SetX(p, ext.x);
        break;
    case 2:
        if (X(lbl_803D575C) > -ext.x) SetX(lbl_803D575C, -ext.x);
        if (X(p) > -ext.x) SetX(p, -ext.x);
        break;
    case 3:
        if (Y(lbl_803D575C) < ext.y) SetY(lbl_803D575C, ext.y);
        if (Y(p) < ext.y) SetY(p, ext.y);
        break;
    case 4:
        if (Y(lbl_803D575C) > -ext.y) SetY(lbl_803D575C, -ext.y);
        if (Y(p) > -ext.y) SetY(p, -ext.y);
        break;
    case 5:
        if (Z(lbl_803D575C) < ext.z) SetZ(lbl_803D575C, ext.z);
        if (Z(p) < ext.z) SetZ(p, ext.z);
        break;
    case 6:
        if (Z(lbl_803D575C) > -ext.z) SetZ(lbl_803D575C, -ext.z);
        if (Z(p) > -ext.z) SetZ(p, -ext.z);
        break;
    case 7:
        lbl_803D575C += push;
        p += push;
        break;
    }
    o->links[idx - 1].pos = lbl_803D575C * *box->rot + *box->pos;
    o->links[idx].pos = p * *box->rot + *box->pos;
    lbl_803D575C = p;
    o->hit = 1;
}
