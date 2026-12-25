#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0xbf800000,0x92600038=0,0x9260003c=0xba000000,0x92700020=0x3f800000,0x92700024=0,0x92700028=0x3a000000,0x9270002c=0 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_RET=fn_8023B9D0=0x92700000
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0xbf800000,0x92600038=0,0x9260003c=0xba000000,0x92700020=0x3f800000,0x92700024=0,0x92700028=0xba000000,0x9270002c=0 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_RET=fn_8023B9D0=0x92700000
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0,0x92600038=0,0x9260003c=0 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0,0x92600038=0x3f800000,0x9260003c=0 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0,0x92600038=0xbf800000,0x9260003c=0 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x92600034=0x7fc00000,0x92600038=0x47000000,0x9260003c=0xc7000000 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_AFTER=fn_8023BF5C:a1+0=0;fn_8023BF5C:a1+4=0;fn_8023BF5C:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1a PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1a PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1a PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x14 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x14 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x14 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x15 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x15 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x15 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28 PPC_RETSEQ=fn_802ABB90=0/0
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=0.0
// ppcdiff-run: PPC_POKE=a1+0x1fc=7
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"

// Head/neck look-at for the actor types set up by fn_80007348 (callback registered there).
// All angles in radians; per-type limits are degrees * lbl_80406F88.

extern "C" {
extern F32 lbl_80406F68;    // pi
extern F32 lbl_80406F6C;    // 2 pi
extern F32 lbl_80406F88;    // degrees -> radians
float fn_8018C24C(float, float);               // atan2f
float fn_8018D424(float);                      // sinf
float fn_8018D25C(float);                      // cosf
}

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
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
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
};

struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void Set(const M4& s) {
        m[0] = s.m[0][0]; m[1] = s.m[0][1]; m[2] = s.m[0][2];
        m[3] = s.m[1][0]; m[4] = s.m[1][1]; m[5] = s.m[1][2];
        m[6] = s.m[2][0]; m[7] = s.m[2][1]; m[8] = s.m[2][2];
    }
    M33(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c;
        m[3] = d; m[4] = e; m[5] = f;
        m[6] = g; m[7] = h; m[8] = i;
    }
    M33 operator*(const M33& r) const {
        return M33(m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6],
                   m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7],
                   m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8],
                   m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6],
                   m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7],
                   m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8],
                   m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6],
                   m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7],
                   m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8]);
    }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Anim;
struct Actor {
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    char p64[0x80 - 0x64];
    GP(Anim) anim;
    char p84[0x1fc - 0x84];
    S32 type;
    const M33& Rot() const { return rot; }
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern U8 lbl_80404D40, lbl_80404D41, lbl_80404D4C, lbl_80404D4D, lbl_80404D5C, lbl_80404D5D;
extern U8 lbl_80404D6C, lbl_80404D6D, lbl_80404D7C, lbl_80404D7D, lbl_80404D8C, lbl_80404D8D;
extern S32 lbl_80404D44, lbl_80404D48, lbl_80404D50, lbl_80404D54, lbl_80404D58, lbl_80404D60;
extern S32 lbl_80404D64, lbl_80404D68, lbl_80404D70, lbl_80404D74, lbl_80404D78, lbl_80404D80;
extern S32 lbl_80404D84, lbl_80404D88, lbl_80404D90, lbl_80404D94;
extern M4 lbl_803BEC54, lbl_803BEC94, lbl_803BECD4, lbl_803BED14, lbl_803BED54, lbl_803BED94;  // base head poses
Vec3f fn_8023BF5C(Actor*, int node);         // node world position
M4* fn_8023B9D0(Actor*, int node);           // node, its world matrix comes first
int fn_802ABB90(Anim*, int layer, int h);
float fn_802ABBCC(Anim*, int layer, int h);
void fn_802ABA90(Anim*, int layer, int h, float v);
void fn_802ABA48(Anim*, int layer, int h, int v);
void fn_802AEC24(M4* node, const M4* m);     // set node local matrix
}

static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(d.x * d.x + d.z * d.z); }
// Reject garbage angles, wrap the others to [-pi, pi].
static inline float Norm(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }

extern "C" void fn_800078E4(Actor* self) {
    int head = 0xff, neck = 0xff;
    M4* base = 0;
    int hTarget = -1, hBlend = -1, hSplit = -1;
    float pitchMin = 3.39e38f, pitchMax = 3.39e38f, yawMin = 3.39e38f, yawMax = 3.39e38f;
    switch (self->type) {
    case 0x1e:
        base = &lbl_803BEC54;
        head = lbl_80404D40;
        neck = lbl_80404D41;
        hTarget = lbl_80404D44;
        hBlend = lbl_80404D48;
        pitchMin = lbl_80406F88 * -30.0f;
        pitchMax = lbl_80406F88 * 60.0f;
        yawMin = lbl_80406F88 * -60.0f;
        yawMax = lbl_80406F88 * 60.0f;
        break;
    case 0x28:
        base = &lbl_803BEC94;
        head = lbl_80404D4C;
        neck = lbl_80404D4D;
        hTarget = lbl_80404D50;
        hBlend = lbl_80404D54;
        hSplit = lbl_80404D58;
        pitchMin = lbl_80406F88 * -30.0f;
        pitchMax = lbl_80406F88 * 60.0f;
        yawMin = lbl_80406F88 * -80.0f;
        yawMax = lbl_80406F88 * 80.0f;
        break;
    case 0x1a:
        base = &lbl_803BECD4;
        head = lbl_80404D5C;
        neck = lbl_80404D5D;
        hTarget = lbl_80404D60;
        hBlend = lbl_80404D64;
        hSplit = lbl_80404D68;
        pitchMin = lbl_80406F88 * -30.0f;
        pitchMax = lbl_80406F88 * 60.0f;
        yawMin = lbl_80406F88 * -40.0f;
        yawMax = lbl_80406F88 * 40.0f;
        break;
    case 0x14:
        base = &lbl_803BED14;
        head = lbl_80404D6C;
        neck = lbl_80404D6D;
        hTarget = lbl_80404D70;
        hBlend = lbl_80404D74;
        hSplit = lbl_80404D78;
        pitchMin = lbl_80406F88 * -30.0f;
        pitchMax = lbl_80406F88 * 15.0f;
        yawMin = lbl_80406F88 * -40.0f;
        yawMax = lbl_80406F88 * 40.0f;
        break;
    case 0x15:
        base = &lbl_803BED54;
        head = lbl_80404D7C;
        neck = lbl_80404D7D;
        hTarget = lbl_80404D80;
        hBlend = lbl_80404D84;
        hSplit = lbl_80404D88;
        pitchMin = lbl_80406F88 * -15.0f;
        pitchMax = lbl_80406F88 * 15.0f;
        yawMin = lbl_80406F88 * -40.0f;
        yawMax = lbl_80406F88 * 40.0f;
        break;
    case 0x1f:
        base = &lbl_803BED94;
        head = lbl_80404D8C;
        neck = lbl_80404D8D;
        hTarget = lbl_80404D90;
        hBlend = lbl_80404D94;
        pitchMin = lbl_80406F88 * -30.0f;
        pitchMax = lbl_80406F88 * 30.0f;
        yawMin = lbl_80406F88 * -45.0f;
        yawMax = lbl_80406F88 * 45.0f;
        break;
    }

    Vec3f hp = fn_8023BF5C(self, head);
    Actor* tgt = PORT_PTR(Actor, fn_802ABB90(self->anim, 3, hTarget));
    if (!tgt) return;
    Vec3f d = tgt->Pos() - hp;
    float yaw = Atan2(d.x, d.z);
    float pitch = Atan2(-d.y, LenXZ(d));
    M33 m;
    m.Set(*fn_8023B9D0(self, neck));
    m = m * self->Rot();
    Vec3f f;
    f = m.Fwd();
    float curYaw = Atan2(f.x, f.z);
    float curPitch = Atan2(-f.y, LenXZ(f));
    yaw = Norm(yaw - curYaw);
    pitch = Norm(pitch - curPitch);
    pitch = Max(pitch, pitchMin);
    pitch = Min(pitch, pitchMax);
    yaw = Max(yaw, yawMin);
    yaw = Min(yaw, yawMax);

    int n = fn_802ABB90(self->anim, 3, hBlend);
    if (hSplit != -1) {
        if (n <= 1 && !(__builtin_fabsf(yaw - fn_802ABBCC(self->anim, 3, hSplit)) <= lbl_80406F88 * 45.0f)) n = 4;
        fn_802ABA90(self->anim, 3, hSplit, yaw);
    }
    if (n > 1) {
        // spread the turn over n frames, starting from where the head already points
        M33 h;
        h.Set(*fn_8023B9D0(self, head));
        h = h * self->Rot();
        Vec3f g;
        g = h.Fwd();
        float hy = Atan2(g.x, g.z);
        float hx = Atan2(-g.y, LenXZ(g));
        hy = Norm(hy - curYaw);
        hx = Norm(hx - curPitch);
        yaw = hy + Norm(yaw - hy) / (float)n;
        pitch = hx + Norm(pitch - hx) / (float)n;
        fn_802ABA48(self->anim, 3, hBlend, n - 1);
    }

    PORT_TEMP0(M4, r);
    r.SetRotZ(yaw);
    {
        PORT_TEMP0(M4, x);
        M4* rx = &x;
        rx->SetRotX(pitch);
        r.Mul(r, *rx);
    }
    M4* node = fn_8023B9D0(self, head);
    PORT_TEMP0(M4, out);
    out.Mul(r, *base);
    fn_802AEC24(node, &out);
}
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1e,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x14,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x14,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x14,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x15,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x15,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x15,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1a,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1a,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1a,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x28,0x80404d44=3,0x80404d48=4,0x80404d50=5,0x80404d54=6,0x80404d58=7,0x80404d60=8,0x80404d64=9,0x80404d68=10,0x80404d70=11,0x80404d74=12,0x80404d78=13,0x80404d80=14,0x80404d84=15,0x80404d88=16 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=0.0
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f,0x80404D90=9,0x80404D94=10 PPC_RETSEQ=fn_802ABB90=0x92600000/0 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f,0x80404D90=9,0x80404D94=10 PPC_RETSEQ=fn_802ABB90=0x92600000/1 PPC_RETF=fn_802ABBCC=100
// ppcdiff-run: PPC_POKE=a1+0x1fc=0x1f,0x80404D90=9,0x80404D94=10 PPC_RETSEQ=fn_802ABB90=0x92600000/3 PPC_RETF=fn_802ABBCC=100
