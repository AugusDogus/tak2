#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/fcmp.h"
struct M44 { F32 m[16]; };
struct M33 { F32 m[9]; };
// One link of the chain (0x34 bytes): scene node, local rotation, velocity/position working vector.
struct Link { GP(char) obj; M33 rot; Vec3f pos; };
// Simulation state of a link (0x6c bytes).
struct State {
    S32 pad0; S32 flags; GP(char) anchor; Vec3f local; Vec3f cur; Vec3f prev; Vec3f old; Vec3f goal;
    Vec3f vel; F32 drag0, drag; F32 stiff, damp, pull; F32 pad68;
};
extern "C" {
extern S32 lbl_80407058;                 // state flag mask: simulated
extern S32 lbl_80407054;                 // state flag mask: pinned
int fn_802AD408(char*);
M44* fn_802AE24C(char*);                 // world matrix of a scene node
void fn_802AE4D8(char*, M44*);           // out a2=16
void fn_8000FBA0(M44*, M44*);            // matrix copy  out a1=16 in a2=16
void fn_8020F088(M44*, M33*, M33*, F32*, F32*, F32*, F32*, F32*, F32*);   // in a1=16 out a2=9 out a3=3 out a4=1 out a5=1 out a6=1 out a7=1 out a8=1
void fn_8024C648(char*, void*, int);
void fn_8024AE10(char*, void*, float);
}
// Affine 4x4 product T = A * B (rotation part and translation row; last column 0,0,0,1).
static inline void Mul(M44* T, const M44* A, const M44* B) {
    int i;
    for (i = 0; i < 3; i++) {
        T->m[i * 4 + 0] = A->m[i * 4 + 0] * B->m[0] + A->m[i * 4 + 1] * B->m[4] + A->m[i * 4 + 2] * B->m[8];
        T->m[i * 4 + 1] = A->m[i * 4 + 0] * B->m[1] + A->m[i * 4 + 1] * B->m[5] + A->m[i * 4 + 2] * B->m[9];
        T->m[i * 4 + 2] = A->m[i * 4 + 0] * B->m[2] + A->m[i * 4 + 1] * B->m[6] + A->m[i * 4 + 2] * B->m[10];
        T->m[i * 4 + 3] = 0.0f;
    }
    T->m[12] = A->m[12] * B->m[0] + A->m[13] * B->m[4] + A->m[14] * B->m[8] + B->m[12];
    T->m[13] = A->m[12] * B->m[1] + A->m[13] * B->m[5] + A->m[14] * B->m[9] + B->m[13];
    T->m[14] = A->m[12] * B->m[2] + A->m[13] * B->m[6] + A->m[14] * B->m[10] + B->m[14];
    T->m[15] = 1.0f;
}
static inline void Mul3(M33* T, const M33* A, const M33* B) {
    int i;
    for (i = 0; i < 3; i++) {
        T->m[i * 3 + 0] = A->m[i * 3 + 0] * B->m[0] + A->m[i * 3 + 1] * B->m[3] + A->m[i * 3 + 2] * B->m[6];
        T->m[i * 3 + 1] = A->m[i * 3 + 0] * B->m[1] + A->m[i * 3 + 1] * B->m[4] + A->m[i * 3 + 2] * B->m[7];
        T->m[i * 3 + 2] = A->m[i * 3 + 0] * B->m[2] + A->m[i * 3 + 1] * B->m[5] + A->m[i * 3 + 2] * B->m[8];
    }
}
static inline Vec3f Xf(const Vec3f& v, const M44* m) {
    return Vec3f(v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8] + m->m[12],
                 v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9] + m->m[13],
                 v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10] + m->m[14]);
}
// Anchor point of a state in chain space: its local offset through the anchor node and the chain's inverse root.
static inline Vec3f Anchor(char* self, State* s) {
    M44* m = fn_802AE24C(s->anchor);
    Vec3f w = Xf(s->local, m);
    return Xf(w, (M44*)(char*)F(GP(char), self, 0x10));
}

// One simulation step (dt) of a dangling chain (hair/rope/tail): `self` has count links (+8, array +0xc) with
// states (+0x3c); the first +0x68 links follow the skeleton. Pinned states snap to their anchor; free ones
// integrate velocity (wind pull toward +0x58, drag, gravity +0x48) and, when constrained (flag 2), a damped
// spring toward a goal (anchor, or the previous link extended along the parent's axis by the bone length).
// Along the skeleton part the frame K is advanced link by link from the direction between successive states.
// Ends with the constraint pass (fn_8024C648) and recurses into the next chain (+0x38).
extern "C" void fn_8024AE10(char* self, void* arg, float dt) {
    F(F32, self, 0x6c) = dt;
    if (!fn_802AD408(F(GP(Link), self, 0xc)[1].obj)) return;
    PORT_TEMP0(M33, K);
    PORT_TEMP0(M33, R);
    if (F(S32, self, 0x68) > 0) {
        char* root = F(GP(Link), self, 0xc)[0].obj;
        M44* local = (M44*)(char*)F(GP(char), root, 0xd8);
        M44* world = fn_802AE24C(root);
        M44 T1;
        M44 C1;
        PORT_TEMP0(M44, T2);
        PORT_TEMP0(M44, D);
        PORT_TEMP0(M44, Fm);
        PORT_TEMP0(F32, o1); PORT_TEMP0(F32, o2); PORT_TEMP0(F32, o3);
        PORT_TEMP0(F32, o4); PORT_TEMP0(F32, o5); PORT_TEMP0(F32, o6);
        Mul(&T1, local, world);
        C1 = T1;
        Mul(&T2, &C1, (M44*)(char*)F(GP(char), self, 0x10));
        fn_8000FBA0(&D, &T2);
        Fm = D;
        fn_8020F088(&Fm, &K, &R, &o1, &o2, &o3, &o4, &o5, &o6);
    }
    int i;
    for (i = 0; i < F(S32, self, 8); i++) {
        if (i > 0 && i <= F(S32, self, 0x68)) {
            M33 T;
            Mul3(&T, &F(GP(Link), self, 0xc)[i].rot, &K);
            R = T;
        }
        State* s = &F(GP(State), self, 0x3c)[i];
        int fl = s->flags;
        int pinned = 0;
        if (!(fl & lbl_80407058) && (fl & lbl_80407054)) pinned = 1;
        if (pinned) {
            s->drag = 0.0f;
            s = &F(GP(State), self, 0x3c)[i];
            Link* n = &F(GP(Link), self, 0xc)[i];
            if (s->anchor != 0) n->pos = Anchor(self, s);
            else n->pos = s->local;
            F(GP(State), self, 0x3c)[i].old = F(GP(Link), self, 0xc)[i].pos;
        } else {
            s->drag = s->drag0;
            Link* n = &F(GP(Link), self, 0xc)[i];
            n->pos = s->vel;
            if (s->flags & 8) {
                Vec3f d = F(Vec3f, self, 0x58) - s->prev;
                n->pos = n->pos + d * (s->pull * F(F32, self, 0x64));
            }
            n->pos = n->pos * s->drag;
            if (s->flags & 4) n->pos = n->pos + F(Vec3f, self, 0x48);
            n->pos = s->prev + n->pos * F(F32, self, 0x6c);
            if (!(s->flags & 2)) {
                n->pos = n->pos * F(F32, self, 0x6c);
                n->pos = n->pos + s->cur;
                s->old = n->pos;
            } else {
                Vec3f tgt;
                if (s->flags & 1) {
                    if (s->anchor != 0) tgt = Anchor(self, s);
                    else tgt = s->local;
                } else {
                    if (s->anchor != 0) {
                        PORT_TEMP0(M44, Q);
                        fn_802AE4D8(s->anchor, &Q);
                        M33* r = &F(GP(Link), self, 0xc)[i].rot;
                        r->m[0] = Q.m[0]; r->m[1] = Q.m[1]; r->m[2] = Q.m[2];
                        r->m[3] = Q.m[4]; r->m[4] = Q.m[5]; r->m[5] = Q.m[6];
                        r->m[6] = Q.m[8]; r->m[7] = Q.m[9]; r->m[8] = Q.m[10];
                    }
                    Vec3f axis(R.m[6], R.m[7], R.m[8]);
                    Link* ln = &F(GP(Link), self, 0xc)[i];
                    float len = F(F32, self, 0x18) * F(F32, F(GP(char), ln->obj, 0xd8), 0xac);
                    tgt = axis * len + ln[-1].pos;
                }
                s = &F(GP(State), self, 0x3c)[i];
                n = &F(GP(Link), self, 0xc)[i];
                float h = F(F32, self, 0x6c);
                Vec3f d = s->cur - s->goal;
                float k = s->stiff;
                float c2 = (s->damp + s->damp) * k;
                Vec3f e = d * c2;
                float g = h * (h * k * k + c2);
                float inv = 1.0f / (g + 1.0f);
                n->pos = n->pos + e;
                n->pos = n->pos * F(F32, self, 0x6c);
                n->pos = n->pos + (s->cur + tgt * g);
                n->pos = n->pos * inv;
                s->old = tgt;
            }
        }
        if (i > 0 && i < F(S32, self, 0x68)) {
            State* s2 = &F(GP(State), self, 0x3c)[i];
            Vec3f d = s2->cur - s2[-1].cur;
            Vec3f z(d.x * R.m[0] + d.y * R.m[1] + d.z * R.m[2],
                    d.x * R.m[3] + d.y * R.m[4] + d.z * R.m[5],
                    d.x * R.m[6] + d.y * R.m[7] + d.z * R.m[8]);
            int ok;
            float l = z.Length();
            if (IsZero(l, 1.0f)) ok = 0;
            else { z *= 1.0f / l; ok = 1; }
            if (!ok) z.Set(0.0f, 0.0f, 1.0f);
            Vec3f y;
            if (!OLe(z.x, 0.99999f)) {
                z.Set(1.0f, 0.0f, 0.0f);
                y.Set(0.0f, 1.0f, 0.0f);
            } else if (!OGe(z.x, -0.99999f)) {
                z.Set(-1.0f, 0.0f, 0.0f);
                y.Set(0.0f, 1.0f, 0.0f);
            } else {
                y.Set(0.0f, z.z, -z.y);
                float l2 = fn_8018CF54(y.y * y.y + y.z * y.z);
                y *= 1.0f / l2;
            }
            Vec3f x(y.y * z.z - z.y * y.z, z.x * y.z - y.x * z.z, y.x * z.y - z.x * y.y);
            M33 Qm;
            M33 T;
            Qm.m[0] = x.x; Qm.m[1] = x.y; Qm.m[2] = x.z;
            Qm.m[3] = y.x; Qm.m[4] = y.y; Qm.m[5] = y.z;
            Qm.m[6] = z.x; Qm.m[7] = z.y; Qm.m[8] = z.z;
            Mul3(&T, &Qm, &R);
            K = T;
        }
    }
    fn_8024C648(self, arg, (int)(F(F32, self, 0x40) * F(F32, self, 0x6c)) + 1);
    if (F(GP(char), self, 0x38) != 0) fn_8024AE10(F(GP(char), self, 0x38), arg, F(F32, self, 0x6c));
}
// ppcdiff-plain: off the original reads uninitialised stack (frame R) when link 0 is spring-constrained without an anchor; steered runs pin link 0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0,0x91200074=0,0x912000dc=0,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0,0x91200074=0x91400000,0x912000dc=0,0x912000e0=0x91410000,0x91200148=0,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0xc,0x91200074=0,0x912000dc=0xc,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0xc,0x91200074=0x91400000,0x912000dc=0xc,0x912000e0=0x91410000,0x91200148=0xc,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=2,0x91200074=0,0x912000dc=2,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=2,0x91200074=0x91400000,0x912000dc=2,0x912000e0=0x91410000,0x91200148=2,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=3,0x91200074=0,0x912000dc=3,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=3,0x91200074=0x91400000,0x912000dc=3,0x912000e0=0x91410000,0x91200148=3,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0xe,0x91200074=0,0x912000dc=0xe,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0xe,0x91200074=0x91400000,0x912000dc=0xe,0x912000e0=0x91410000,0x91200148=0xe,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0xf,0x91200074=0,0x912000dc=0xf,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0xf,0x91200074=0x91400000,0x912000dc=0xf,0x912000e0=0x91410000,0x91200148=0xf,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0x20,0x91200074=0,0x912000dc=0x20,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0x20,0x91200074=0x91400000,0x912000dc=0x20,0x912000e0=0x91410000,0x91200148=0x20,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0x30,0x91200074=0,0x912000dc=0x30,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0x30,0x91200074=0x91400000,0x912000dc=0x30,0x912000e0=0x91410000,0x91200148=0x30,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=4,0x91200074=0,0x912000dc=4,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=4,0x91200074=0x91400000,0x912000dc=4,0x912000e0=0x91410000,0x91200148=4,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=8,0x91200074=0,0x912000dc=8,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=8,0x91200074=0x91400000,0x912000dc=8,0x912000e0=0x91410000,0x91200148=8,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=2,0x91200004=0x20,0x91200008=0,0x91200070=0xa,0x91200074=0,0x912000dc=0xa,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0x91400000,0x91200070=0xa,0x91200074=0x91400000,0x912000dc=0xa,0x912000e0=0x91410000,0x91200148=0xa,0x9120014c=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=0,0x91200004=0x20,0x91200008=0,0x91200070=0xc,0x91200074=0,0x912000dc=3,0x912000e0=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=3,a1+0x68=5,0x91200004=0x20,0x91200008=0,0x91200070=2,0x91200074=0x91400000,0x912000dc=3,0x912000e0=0x91400000
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=0,a1+0x68=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+0xc=0x91100000,a1+0x3c=0x91200000,a1+0x10=0x91300000,0x80407058=0x10,0x80407054=0x20,a1+8=4,a1+0x68=3,0x91200004=0x20,0x91200008=0,0x91200070=0x20,0x91200074=0,0x912000dc=0x20,0x912000e0=0,0x91200148=0x20,0x9120014c=0,0x91200018=0,0x9120001c=0,0x91200020=0,0x91200084=0,0x91200088=0,0x9120008c=0,0x912000f0=0x41200000,0x912000f4=0,0x912000f8=0
// ppcdiff-run: PPC_RET=fn_802AD408=0
// ppcdiff-run: PPC_RET=fn_802AD408=1 PPC_POKE=a1+8=0,a1+0x68=0,a1+0x38=0
