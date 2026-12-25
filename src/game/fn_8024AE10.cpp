#include "port/types.h"
extern "C" float fn_8018CF54(float x);   // sqrtf
// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
static inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Mtx33 { F32 m[9]; };
// math/vec.h's Vec3f, except that + and - read the components through value getters. With plain members the
// addresses of the gravity and the wind stay in the loop body.
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(X() - o.X(), Y() - o.Y(), Z() - o.Z()); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
};
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33 operator*(const M33& r) const {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        return t;
    }
    // matrix times column vector
    Vec3f operator*(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[3] + v.y * m[4] + v.z * m[5],
                     v.x * m[6] + v.y * m[7] + v.z * m[8]);
    }
    Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); }
    void SetRows(const Vec3f& x, const Vec3f& y, const Vec3f& z) {
        m[0] = x.x; m[1] = x.y; m[2] = x.z;
        m[3] = y.x; m[4] = y.y; m[5] = y.z;
        m[6] = z.x; m[7] = z.y; m[8] = z.z;
    }
};
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    // the same product written out element by element
    M4 Times(const M4& b) const
    {
        PORT_TEMP0(M4, t);
        t.m[0][0] = m[0][0] * b.m[0][0] + m[0][1] * b.m[1][0] + m[0][2] * b.m[2][0];
        t.m[0][1] = m[0][0] * b.m[0][1] + m[0][1] * b.m[1][1] + m[0][2] * b.m[2][1];
        t.m[0][2] = m[0][0] * b.m[0][2] + m[0][1] * b.m[1][2] + m[0][2] * b.m[2][2];
        t.m[0][3] = 0.0f;
        t.m[1][0] = m[1][0] * b.m[0][0] + m[1][1] * b.m[1][0] + m[1][2] * b.m[2][0];
        t.m[1][1] = m[1][0] * b.m[0][1] + m[1][1] * b.m[1][1] + m[1][2] * b.m[2][1];
        t.m[1][2] = m[1][0] * b.m[0][2] + m[1][1] * b.m[1][2] + m[1][2] * b.m[2][2];
        t.m[1][3] = 0.0f;
        t.m[2][0] = m[2][0] * b.m[0][0] + m[2][1] * b.m[1][0] + m[2][2] * b.m[2][0];
        t.m[2][1] = m[2][0] * b.m[0][1] + m[2][1] * b.m[1][1] + m[2][2] * b.m[2][1];
        t.m[2][2] = m[2][0] * b.m[0][2] + m[2][1] * b.m[1][2] + m[2][2] * b.m[2][2];
        t.m[2][3] = 0.0f;
        t.m[3][0] = m[3][0] * b.m[0][0] + m[3][1] * b.m[1][0] + m[3][2] * b.m[2][0] + b.m[3][0];
        t.m[3][1] = m[3][0] * b.m[0][1] + m[3][1] * b.m[1][1] + m[3][2] * b.m[2][1] + b.m[3][1];
        t.m[3][2] = m[3][0] * b.m[0][2] + m[3][1] * b.m[1][2] + m[3][2] * b.m[2][2] + b.m[3][2];
        t.m[3][3] = 1.0f;
        return t;
    }
    void GetRot(M33& r) const
    {
        r.m[0] = m[0][0]; r.m[1] = m[0][1]; r.m[2] = m[0][2];
        r.m[3] = m[1][0]; r.m[4] = m[1][1]; r.m[5] = m[1][2];
        r.m[6] = m[2][0]; r.m[7] = m[2][1]; r.m[8] = m[2][2];
    }
};
// row vector times affine matrix
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
struct Bone { M4 local; char p40[0xac - 0x40]; F32 length; };
struct Node { char p0[0xd8]; GP(Bone) bone; };
// One link of the chain: scene node, local rotation, position.
struct Link { GP(Node) node; M33 rot; Vec3f pos; };
// Simulation state of a link.
struct State {
    S32 f0;
    S32 flags;            // 0x04
    GP(Node) anchor;      // 0x08
    Vec3f local;          // 0x0c, position in the anchor's frame
    Vec3f cur;            // 0x18
    Vec3f vel;            // 0x24
    Vec3f next;           // 0x30
    Vec3f goal;           // 0x3c
    Vec3f force;          // 0x48
    F32 invMass0;         // 0x54
    F32 invMass;          // 0x58
    F32 stiff;            // 0x5c
    F32 damp;             // 0x60
    F32 pull;             // 0x64
    F32 f68;
};
extern "C" {
extern S32 lbl_80407058;                 // state flag mask: simulated
extern S32 lbl_80407054;                 // state flag mask: pinned
int fn_802AD408(Node*);
const M4* fn_802AE24C(Node*);            // world matrix of a scene node
void fn_802AE4D8(Node*, M4*);             // out a2=16
int fn_8020F088(M4*, M33*, Vec3f*, F32*, F32*, F32*, F32*, F32*, F32*);   // in a1=16 out a2=9 out a3=3 out a4=1 out a5=1 out a6=1 out a7=1 out a8=1
}
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = a.Y() * b.Z() - b.Y() * a.Z();
    float y = -(a.X() * b.Z() - b.X() * a.Z());
    float z = a.X() * b.Y() - b.X() * a.Y();
    Self(r).Set(x, y, z);
    return r;
}
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    GP(M4) view;          // 0x10
    S32 f14;
    F32 scale;            // 0x18
    char p1c[0x38 - 0x1c];
    GP(Chain) nextChain;  // 0x38
    GP(State) states;     // 0x3c
    F32 rate;             // 0x40
    S32 f44;
    Vec3f gravity;        // 0x48
    S32 f54;
    Vec3f wind;           // 0x58
    F32 windScale;        // 0x64
    S32 skeleton;         // 0x68, number of links that follow the skeleton
    F32 dt;               // 0x6c
    int Pinned(int i) const {
        int r = 0;
        if (!(states[i].flags & lbl_80407058) && (states[i].flags & lbl_80407054)) r = 1;
        return r;
    }
};
extern "C" void fn_8024C648(Chain*, void*, int);
// One simulation step (dt) of a dangling chain (hair/rope/tail): `self` has count links (+8, array +0xc) with
// states (+0x3c); the first +0x68 links follow the skeleton. Pinned states snap to their anchor; free ones
// integrate velocity (wind pull toward +0x58, drag, gravity +0x48) and, when constrained (flag 2), a damped
// spring toward a goal (anchor, or the previous link extended along the parent's axis by the bone length).
// Along the skeleton part the frame K is advanced link by link from the direction between successive states.
// Ends with the constraint pass (fn_8024C648) and recurses into the next chain (+0x38).
extern "C" void fn_8024AE10(Chain* self, float dt, void* arg)
{
    self->dt = dt;
    if (fn_802AD408(self->links[1].node)) {
        PORT_TEMP0(M33, K);
        if (self->skeleton > 0) {
            PORT_TEMP0(M4, m);
            PORT_TEMP0(Vec3f, pos);
            PORT_TEMP0(F32, a); PORT_TEMP0(F32, b); PORT_TEMP0(F32, c);
            PORT_TEMP0(F32, d); PORT_TEMP0(F32, e); PORT_TEMP0(F32, f);
            Node* n = self->links[0].node;
            m = n->bone->local.Times(*fn_802AE24C(n)) * *self->view;
            fn_8020F088(&m, &K, &pos, &a, &b, &c, &d, &e, &f);
        }
        PORT_TEMP0(M4, Q);
        PORT_TEMP0(M33, R);                  // keeps the last skeleton link's frame for the links behind it
        PORT_TEMP0(M33, B);
        Vec3f x, y, z, goal;
        for (int i = 0; i < self->count; i++) {
            if (i > 0 && i <= self->skeleton) R = self->links[i].rot * K;
            if (self->Pinned(i)) {
                self->states[i].invMass = 0.0f;
                if (self->states[i].anchor) self->links[i].pos = self->states[i].local * *fn_802AE24C(self->states[i].anchor) * *self->view;
                else self->links[i].pos = self->states[i].local;
                self->states[i].next = self->links[i].pos;
            } else {
                self->states[i].invMass = self->states[i].invMass0;
                self->links[i].pos = self->states[i].force;
                if (self->states[i].flags & 8) {
                    float k = self->states[i].pull * self->windScale;
                    self->links[i].pos += (self->wind - self->states[i].vel) * k;
                }
                self->links[i].pos *= self->states[i].invMass;
                if (self->states[i].flags & 4) self->links[i].pos += self->gravity;
                self->links[i].pos = self->states[i].vel + self->links[i].pos * self->dt;
                if (!(self->states[i].flags & 2)) {
                    self->links[i].pos *= self->dt;
                    self->links[i].pos += self->states[i].cur;
                    self->states[i].next = self->links[i].pos;
                } else {
                    if (self->states[i].flags & 1) {
                        if (self->states[i].anchor) goal = self->states[i].local * *fn_802AE24C(self->states[i].anchor) * *self->view;
                        else goal = self->states[i].local;
                    } else {
                        if (self->states[i].anchor) {
                            fn_802AE4D8(self->states[i].anchor, &Q);
                            Q.GetRot(self->links[i].rot);
                        }
                        goal = R.Row2();
                        goal = goal * (self->scale * self->links[i].node->bone->length) + self->links[i - 1].pos;
                    }
                    float c = 2.0f * self->states[i].damp * self->states[i].stiff;
                    float g = self->dt * (self->dt * self->states[i].stiff * self->states[i].stiff + c);
                    float inv = 1.0f / (g + 1.0f);
                    self->links[i].pos += (self->states[i].cur - self->states[i].goal) * c;
                    self->links[i].pos *= self->dt;
                    self->links[i].pos += self->states[i].cur + goal * g;
                    self->links[i].pos *= inv;
                    self->states[i].next = goal;
                }
            }
            if (i > 0 && i < self->skeleton) {
                z = R * (self->states[i].cur - self->states[i - 1].cur);
                if (!Normalize(z)) z.Set(0.0f, 0.0f, 1.0f);
                if (!(z.x <= 0.99999f)) {
                    z.Set(1.0f, 0.0f, 0.0f);
                    y.Set(0.0f, 1.0f, 0.0f);
                } else if (!(z.x >= -0.99999f)) {
                    z.Set(-1.0f, 0.0f, 0.0f);
                    y.Set(0.0f, 1.0f, 0.0f);
                } else {
                    y.Set(0.0f, z.z, -z.y);
                    Norm(y);
                }
                x = Cross(y, z);
                B.SetRows(x, y, z);
                K = B * R;
            }
        }
        fn_8024C648(self, arg, (int)(self->rate * self->dt) + 1);
        if (self->nextChain) fn_8024AE10(self->nextChain, self->dt, arg);
    }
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
