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
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"

// Head/neck look-at for the actor types set up by fn_80007348 (callback registered there).
// All angles in radians; per-type limits are degrees * lbl_80406F88.

struct Mtx44 { F32 m[4][4]; };

extern "C" {
extern F32 lbl_80406F68;    // pi
extern F32 lbl_80406F6C;    // 2 pi
extern F32 lbl_80406F88;    // degrees -> radians
extern unsigned char lbl_80404D40, lbl_80404D41, lbl_80404D4C, lbl_80404D4D, lbl_80404D5C, lbl_80404D5D;
extern unsigned char lbl_80404D6C, lbl_80404D6D, lbl_80404D7C, lbl_80404D7D, lbl_80404D8C, lbl_80404D8D;
extern S32 lbl_80404D44, lbl_80404D48, lbl_80404D50, lbl_80404D54, lbl_80404D58, lbl_80404D60;
extern S32 lbl_80404D64, lbl_80404D68, lbl_80404D70, lbl_80404D74, lbl_80404D78, lbl_80404D80;
extern S32 lbl_80404D84, lbl_80404D88, lbl_80404D90, lbl_80404D94;
extern Mtx44 lbl_803BEC54, lbl_803BEC94, lbl_803BECD4, lbl_803BED14, lbl_803BED54, lbl_803BED94;  // base head poses
Vec3f fn_8023BF5C(void* actor, int node);      // node world position
F32* fn_8023B9D0(void* actor, int node);     // node matrix (4 floats per row)
int fn_802ABB90(void* anim, int layer, int h);
float fn_802ABBCC(void* anim, int layer, int h);
void fn_802ABA90(void* anim, int layer, int h, float v);
void fn_802ABA48(void* anim, int layer, int h, int v);
float fn_8018C24C(float, float);               // atan2f
float fn_8018D424(float);                      // sinf
float fn_8018D25C(float);                      // cosf
void fn_8000FBA0(Mtx44* dst, const Mtx44* src);  // matrix copy; out a1=16 in a2=16
void fn_802AEC24(void* node, Mtx44* m);        // set node local matrix
}

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Sane(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}
static inline float Max(float a, float b) { float r = b; if (a > b) r = a; return r; }
static inline float Min(float a, float b) { float r = b; if (a < b) r = a; return r; }

// Yaw/pitch of a node's forward (z) axis in world space (node rotation * actor rotation).
static inline void Facing(char* actor, int node, float& yaw, float& pitch) {
    F32* n = fn_8023B9D0(actor, node);
    const Mtx33& A = F(Mtx33, actor, 0x40);
    Vec3f fwd = Vec3f(n[8], n[9], n[10]) * A;
    yaw = Atan2(fwd.x, fwd.z);
    pitch = Atan2(-fwd.y, fn_8018CF54(fwd.x * fwd.x + fwd.z * fwd.z));
}

// c = a * b for affine 4x4 matrices (row vectors, translation in row 3).
#define AROW(i) \
    c.m[i][0] = a.m[i][0] * b.m[0][0] + a.m[i][1] * b.m[1][0] + a.m[i][2] * b.m[2][0]; \
    c.m[i][1] = a.m[i][0] * b.m[0][1] + a.m[i][1] * b.m[1][1] + a.m[i][2] * b.m[2][1]; \
    c.m[i][2] = a.m[i][0] * b.m[0][2] + a.m[i][1] * b.m[1][2] + a.m[i][2] * b.m[2][2];
static inline void Affine(Mtx44& c, const Mtx44& a, const Mtx44& b) {
    AROW(0) c.m[0][3] = 0.0f;
    AROW(1) c.m[1][3] = 0.0f;
    AROW(2) c.m[2][3] = 0.0f;
    AROW(3)
    c.m[3][0] += b.m[3][0];
    c.m[3][1] += b.m[3][1];
    c.m[3][2] += b.m[3][2];
    c.m[3][3] = 1.0f;
}
#undef AROW

extern "C" void fn_800078E4(char* self) {
    float pitchMin = 3.39e38f, pitchMax = 3.39e38f, yawMin = 3.39e38f, yawMax = 3.39e38f;
    int head = 0xff, neck = 0xff;
    Mtx44* base = 0;
    int hTarget = -1, hBlend = -1, hSplit = -1;
    float deg = lbl_80406F88;
    switch (F(int, self, 0x1fc)) {
    case 0x1e:
        pitchMin = deg * -30.0f; pitchMax = deg * 60.0f; yawMin = deg * -60.0f; yawMax = pitchMax;
        base = &lbl_803BEC54; head = lbl_80404D40; neck = lbl_80404D41;
        hTarget = lbl_80404D44; hBlend = lbl_80404D48;
        break;
    case 0x28:
        pitchMin = deg * -30.0f; pitchMax = deg * 60.0f; yawMin = deg * -80.0f; yawMax = deg * 80.0f;
        base = &lbl_803BEC94; head = lbl_80404D4C; neck = lbl_80404D4D;
        hTarget = lbl_80404D50; hBlend = lbl_80404D54; hSplit = lbl_80404D58;
        break;
    case 0x1a:
        pitchMin = deg * -30.0f; pitchMax = deg * 60.0f; yawMin = deg * -40.0f; yawMax = deg * 40.0f;
        base = &lbl_803BECD4; head = lbl_80404D5C; neck = lbl_80404D5D;
        hTarget = lbl_80404D60; hBlend = lbl_80404D64; hSplit = lbl_80404D68;
        break;
    case 0x14:
        pitchMin = deg * -30.0f; pitchMax = deg * 15.0f; yawMin = deg * -40.0f; yawMax = deg * 40.0f;
        base = &lbl_803BED14; head = lbl_80404D6C; neck = lbl_80404D6D;
        hTarget = lbl_80404D70; hBlend = lbl_80404D74; hSplit = lbl_80404D78;
        break;
    case 0x15:
        pitchMin = deg * -15.0f; pitchMax = deg * 15.0f; yawMin = deg * -40.0f; yawMax = deg * 40.0f;
        base = &lbl_803BED54; head = lbl_80404D7C; neck = lbl_80404D7D;
        hTarget = lbl_80404D80; hBlend = lbl_80404D84; hSplit = lbl_80404D88;
        break;
    case 0x1f:
        pitchMin = deg * -30.0f; pitchMax = deg * 30.0f; yawMin = deg * -45.0f; yawMax = deg * 45.0f;
        base = &lbl_803BED94; head = lbl_80404D8C; neck = lbl_80404D8D;
        hTarget = lbl_80404D90; hBlend = lbl_80404D94;
        break;
    }

    Vec3f hp = fn_8023BF5C(self, head);
    char* anim = F(char*, self, 0x80);
    char* tgt = PORT_PTR(char, fn_802ABB90(anim, 3, hTarget));
    if (!tgt) return;
    Vec3f d = F(Vec3f, tgt, 0x34) - hp;
    float yawT = Atan2(d.x, d.z);
    float pitchT = Atan2(-d.y, fn_8018CF54(d.x * d.x + d.z * d.z));
    float curYaw, curPitch;
    Facing(self, neck, curYaw, curPitch);
    float yaw = WrapPi(Sane(yawT - curYaw));
    float pitch = WrapPi(Sane(pitchT - curPitch));
    pitch = Min(Max(pitch, pitchMin), pitchMax);
    yaw = Min(Max(yaw, yawMin), yawMax);

    int n = fn_802ABB90(F(char*, self, 0x80), 3, hBlend);
    if (hSplit != -1) {
        if (n <= 1 && !(__builtin_fabsf(yaw - fn_802ABBCC(F(char*, self, 0x80), 3, hSplit)) <= lbl_80406F88 * 45.0f))
            n = 4;
        fn_802ABA90(F(char*, self, 0x80), 3, hSplit, yaw);
    }
    if (n > 1) {
        // spread the turn over n frames, starting from where the head already points
        float hy, hpch;
        Facing(self, head, hy, hpch);
        float a = WrapPi(Sane(hy - curYaw));
        float b = WrapPi(Sane(hpch - curPitch));
        yaw = a + WrapPi(Sane(yaw - a)) / (float)n;
        pitch = b + WrapPi(Sane(pitch - b)) / (float)n;
        fn_802ABA48(F(char*, self, 0x80), 3, hBlend, n - 1);
    }

    float sy = fn_8018D424(yaw), cy = fn_8018D25C(yaw);
    Mtx44 rz;
    rz.m[0][0] = cy;
    rz.m[0][1] = sy;
    rz.m[0][2] = 0.0f;
    rz.m[0][3] = 0.0f;
    rz.m[1][0] = -sy;
    rz.m[1][1] = cy;
    rz.m[1][2] = 0.0f;
    rz.m[1][3] = 0.0f;
    rz.m[2][0] = 0.0f;
    rz.m[2][1] = 0.0f;
    rz.m[2][2] = 1.0f;
    rz.m[2][3] = 0.0f;
    rz.m[3][0] = 0.0f;
    rz.m[3][1] = 0.0f;
    rz.m[3][2] = 0.0f;
    rz.m[3][3] = 1.0f;   // element stores: a brace initialiser made g++ emit a memset the original does not have
    float sp = fn_8018D424(pitch), cp = fn_8018D25C(pitch);
    Mtx44 rx;
    rx.m[0][0] = 1.0f;
    rx.m[0][1] = 0.0f;
    rx.m[0][2] = 0.0f;
    rx.m[0][3] = 0.0f;
    rx.m[1][0] = 0.0f;
    rx.m[1][1] = cp;
    rx.m[1][2] = sp;
    rx.m[1][3] = 0.0f;
    rx.m[2][0] = 0.0f;
    rx.m[2][1] = -sp;
    rx.m[2][2] = cp;
    rx.m[2][3] = 0.0f;
    rx.m[3][0] = 0.0f;
    rx.m[3][1] = 0.0f;
    rx.m[3][2] = 0.0f;
    rx.m[3][3] = 1.0f;
    Mtx44 t;
    Affine(t, rz, rx);
    fn_8000FBA0(&rz, &t);
    void* node = fn_8023B9D0(self, head);
    Mtx44 out;
    Affine(t, rz, *base);
    fn_8000FBA0(&out, &t);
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
