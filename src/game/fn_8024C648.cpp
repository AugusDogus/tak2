// ppcdiff-plain: off unsteered inputs never get through the object setup (every plain/sane trial is skipped); the steered runs cover 1065/1065
#include "port/types.h"
#include "game/vtab.h"
// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
static inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Mtx33 { F32 m[9]; };
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator+(float s) const { return Vec3f(x + s, y + s, z + s); }
    Vec3f operator-(float s) const { return Vec3f(x - s, y - s, z - s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(float s) { *this = *this + s; return *this; }
    Vec3f operator-=(float s) { *this = *this - s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    Vec3f operator-=(const Vec3f& o) { Vec3f t = *this - o; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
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
};
// row vector times affine matrix
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
static inline Vec3f InvMul(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Min(float a, float b) { if (b < a) return b; return a; }
static inline float Max(float a, float b) { if (b > a) return b; return a; }
static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Bone { M4 local; };
struct Node { char p0[0xd8]; GP(Bone) bone; };
// One link of the chain: scene node, local rotation, position.
struct Link { GP(Node) node; F32 rot[9]; Vec3f pos; };
// Simulation state of a link.
struct State {
    F32 restSq;           // squared rest length to the previous link, per unit of scale
    S32 flags;            // 0x04
    GP(Node) anchor;      // 0x08
    Vec3f local;          // 0x0c
    Vec3f cur;            // 0x18
    Vec3f vel;            // 0x24
    Vec3f next;           // 0x30
    Vec3f goal;           // 0x3c
    Vec3f force;          // 0x48
    F32 invMass0;         // 0x54
    F32 invMass;          // 0x58
    char p5c[0xc];
    F32 radius;           // 0x68
};
// Oriented box the chain collides with (kind 2).
struct Body { S32 kind; char p4[0x1c]; GP(Mtx33) rot; GP(Vec3f) pos; };
struct BodyIter {
    S32 cur, count, cap;
    GP(GP(Body)) items;
    Body* Find()
    {
        while (cur < count) {
            if (items[cur]->kind == 2) return items[cur];
            cur++;
        }
        return 0;
    }
    Body* First() { cur = 0; return Find(); }
    Body* Next() { cur++; return Find(); }
};
struct Hook { virtual void Run(); };
extern "C" {
extern S32 lbl_80407058;                 // state flag mask: simulated
extern S32 lbl_80407054;                 // state flag mask: pinned
extern S32 lbl_80407068;                 // state flag mask: no collision
extern Vec3f lbl_803D575C;               // last point in the frame of a body
}
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    GP(M4) view;          // 0x10
    F32 margin;           // 0x14
    F32 scale;            // 0x18
    Vec3f lo;             // 0x1c
    Vec3f hi;             // 0x28
    char p34[8];
    GP(State) states;     // 0x3c
    char p40[0x54 - 0x40];
    GP(Hook) hook;        // 0x54
    char p58[0x70 - 0x58];
    S32 hit;              // 0x70
    char p74[0xa4 - 0x74];
    GP(Node) boxNode;     // 0xa4
    M4 boxLocal;          // 0xa8
    Vec3f boxExt;         // 0xe8
    S32 boxOn;            // 0xf4
    M4 box;               // 0xf8
    M4 boxInv;            // 0x138
    void Grow(const Vec3f& c) { lo = Min(lo, c); hi = Max(hi, c); }
    const Vec3f& Ext() const { return boxExt; }
    int Pinned(int i) const {
        int r = 0;
        if (!(states[i].flags & lbl_80407058) && (states[i].flags & lbl_80407054)) r = 1;
        return r;
    }
    int Collides(int i) const {
        int r = 0;
        if (!(!(states[i].flags & lbl_80407058) && (states[i].flags & lbl_80407054)) && !(states[i].flags & lbl_80407068)) r = 1;
        return r;
    }
};
extern "C" {
void fn_8024E238(Chain* t, Body* b, Vec3f* pos, Vec3f* g, Vec3f* out, float r);   // in a3=3 a4=3 out a5=3
int fn_8024E5AC(Chain* t, Vec3f* g, Vec3f* v);       // in a2=3 a3=3
int fn_8024E620(Chain* t, Vec3f* g, Vec3f* v);       // in a2=3 a3=3
void fn_8024E710(Chain* t, int r, Body* b, Vec3f* g, Vec3f* v, Vec3f* pos);   // in a4=3 a5=3 a6=3
void fn_8024D6EC(Chain* t, int idx, Body* b);
const M4* fn_802AE24C(Node*);            // world matrix of a scene node
void fn_8020E6CC(M4* m, M4* inv);        // in a1=16 out a2=16
}
// Chain constraint pass: n relaxation sweeps of the link lengths, collision of the chain against every type-2 body of the
// iterator, optional clamp of flagged links to a box in the frame of the attachment node, the owner hook, and the bounds.
extern "C" void fn_8024C648(Chain* self, BodyIter* it, int n)
{
    Vec3f d;
    int i;
    float r2 = self->scale * self->scale;
    for (int s = 0; s < n; s++) {
        for (i = 1; i < self->count; i++) {
            d = self->links[i].pos - self->links[i - 1].pos;
            float num = LenSq(d);
            float rest = r2 * self->states[i].restSq;
            float den = (num + rest) * (self->states[i - 1].invMass + self->states[i].invMass);
            num -= rest;
            if (!IsZero(den, num)) {
                num /= den;
                d *= num;
                self->links[i - 1].pos += d * self->states[i - 1].invMass;
                self->links[i].pos -= d * self->states[i].invMass;
            }
        }
    }
    self->hit = 0;
    if (it) {
        for (Body* b = it->First(); b; b = it->Next()) {
            if (self->Collides(0)) {
                if (!self->Collides(1)) {
                    PORT_TEMP0(Vec3f, v);
                    fn_8024E238(self, b, &self->links[0].pos, &lbl_803D575C, &v, self->scale * self->states[0].radius);
                    if (fn_8024E5AC(self, &lbl_803D575C, &v)) {
                        int side = fn_8024E620(self, &lbl_803D575C, &v);
                        fn_8024E710(self, side, b, &lbl_803D575C, &v, &self->links[0].pos);
                        self->hit = 1;
                    }
                } else {
                    lbl_803D575C = InvMul(self->links[0].pos - *b->pos, *b->rot);
                }
            }
            for (i = 1; i < self->count; i++) fn_8024D6EC(self, i, b);
        }
    }
    if (self->boxOn) {
        if (self->boxNode) {
            self->box = (self->boxLocal * self->boxNode->bone->local).Times(*fn_802AE24C(self->boxNode)) * *self->view;
            fn_8020E6CC(&self->box, &self->boxInv);
        }
        for (i = 0; i < self->count; i++) {
            if (!self->Pinned(i) && (self->states[i].flags & 0x10)) {
                Vec3f p = self->links[i].pos * self->boxInv;
                if (!(p.x <= self->Ext().x)) p.x = self->Ext().x;
                else if (!(p.x >= -self->Ext().x)) p.x = -self->Ext().x;
                if (!(p.y <= self->Ext().y)) p.y = self->Ext().y;
                else if (!(p.y >= -self->Ext().y)) p.y = -self->Ext().y;
                if (!(p.z <= self->Ext().z)) p.z = self->Ext().z;
                else if (!(p.z >= -self->Ext().z)) p.z = -self->Ext().z;
                self->links[i].pos = p * self->box;
            }
        }
    }
    if (self->hook) self->hook->Run();
    self->lo = self->states[0].cur;
    self->hi = self->states[0].cur;
    for (i = 1; i < self->count; i++) {
        self->Grow(self->states[i].cur);
    }
    self->lo -= self->margin * self->scale;
    self->hi += self->margin * self->scale;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=1,0x92610070=2,0x926100dc=17
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=3,0x92610070=1,0x926100dc=16
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=1,0x92610070=1,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=16,0x92610070=1,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=3,0x92610070=18,0x926100dc=17
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=0,0x92610070=33,0x926100dc=16
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=17,0x92610070=33,0x926100dc=17
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=33,0x92610070=17,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=3,0x92610070=18,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=1,0x92610070=0,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=17,0x92610070=1,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=18,0x92610070=3,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=18,0x92610070=3,0x926100dc=33
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=2 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=17,0x92610070=1,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=17,0x92610070=3,0x926100dc=17
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=2 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=17,0x92610070=18,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=2 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=0,0x92610070=32,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=0,0x92610070=1,0x926100dc=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=2,0x92610070=32,0x926100dc=32
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=0,0x92610070=33,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=2 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=18,0x92610070=1,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=2,0x92610070=17,0x926100dc=33
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=16,0x92610070=1,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=18,0x92610070=0,0x926100dc=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=0,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=32,0x92610070=18,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=33,0x92610070=2,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=2 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=1,0x92610070=0,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=16,0x92610070=18,0x926100dc=16
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=2 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=3,0x92610070=1,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=2,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=2,0x92610070=32,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=2 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=1,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=0,0x92610070=2,0x926100dc=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=0 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=16,0x92610070=1,0x926100dc=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=0 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=2,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=16,0x92610070=1,0x926100dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=3,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0x92690000,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=1,0x92610070=33,0x926100dc=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92620000,a3=2 PPC_RET=fn_8024E5AC=1,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=2,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0x92660000,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=2,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=16,0x92610070=1,0x926100dc=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0,a3=1 PPC_RET=fn_8024E5AC=0,fn_802AE24C=0x926c0000 PPC_POKE=a1+8=1,a1+0xc=0x92600000,a1+0x3c=0x92610000,a1+0xf4=1,a1+0xa4=0,0x926600d8=0x92670000,a1+0x10=0x92680000,a1+0x54=0,0x92620004=0,0x9262000c=0x92630000,0x92630000=0x92640000,0x92630004=0x92650000,0x92640000=1,0x92650000=1,0x92640020=0x926a0000,0x92640024=0x926b0000,0x92650020=0x926a0000,0x92650024=0x926b0000,0x92610004=32,0x92610070=16,0x926100dc=18
