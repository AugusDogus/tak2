#include "port/types.h"
#include "math/vec.h"
struct Quat { F32 x, y, z, w; };
struct Camera {
    char pad0[0x30];
    Vec3f pos;      // 0x30
    Vec3f target;   // 0x3c
};
struct Command {
    char pad0[0x38];
    GP(Camera) camera;   // 0x38
    char pad3c[0x54];
    Vec3f startPos;      // 0x90
    Quat startRot;       // 0x9c
    char padac[0x84];
    U32 flags;           // 0x130
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern F32 lbl_80406F8C;   // radians -> degrees
void fn_800FC350(Camera*);
float atan2f(float, float);   // atan2f
float tanf(float);          // tanf
void fn_8020F25C(Quat*, float, float, float);   // quaternion from Euler angles in degrees
}

// Track keyframe: time, value.
struct Key {
    F32 t, v;
    Key() {}
    Key(float a, float b) { t = a; v = b; }
    Key operator-(const Key& o) const { Key r; r.t = t - o.t; r.v = v - o.v; return r; }
    Key operator+(const Key& o) const { Key r; r.t = t + o.t; r.v = v + o.v; return r; }
    Key operator*(float s) const { Key r; r.t = t * s; r.v = v * s; return r; }
    Key operator/(float s) const { float k = 1.0f / s; Key r; r.t = t * k; r.v = v * k; return r; }
    float Value() const { return v; }
    void SetValue(float a) { v = a; }
};
// Track: count at +0x10, keys from +0x1c (bezier: 3 keys per segment, key 3k is on the curve).
struct Track {
    char pad0[0x10];
    S32 count;       // 0x10
    char pad14[0x8];
    Key keys[1];     // 0x1c
    Key* Get(int i) { return &keys[i]; }
};
// Channel being edited: kind (1-3 position axis, 4-7 rotation, 0xc field of view) and its track.
struct Chan {
    S32 kind;
    GP(Track) trk;
    int Count() { return trk ? (int)trk->count : 0; }
    Key* Get(int i) { return trk ? trk->Get(i) : 0; }
    void Set(int i, const Key& k) { if (trk) trk->keys[i] = k; }
};

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Pitch(const Vec3f& d) { return Atan2(-d.y, sqrtf(d.x * d.x + d.z * d.z)); }
static inline float Yaw(const Vec3f& d) { return Atan2(d.x, d.z); }

static inline float ToRad(float d) { return lbl_80406F88 * d; }
static inline void SetZW(Quat& q, float z, float w) { q.z = z; q.w = w; }

// Re-fit one bezier segment (keys i..i+3) after the end key changed: the two inner keys sit at
// 1/3 and 2/3 of the way from the first to the last key. start != 0 reads the start pose of the
// command, otherwise the camera.
extern "C" void fn_80035030(Command* e, Chan* c, int start) {
    if (!c->Count()) return;
    int i;
    if (start) i = 0;
    else i = (c->Count() - 1) * 3;
    Key P[4];
    P[0] = *c->Get(i);
    P[3] = *c->Get(i + 3);
    Vec3f A;
    Quat B;
    int dst, src;
    if (start) {
        dst = 0;
        src = 3;
        A = e->startPos;
        B = e->startRot;
    } else {
        dst = 3;
        src = 0;
        fn_800FC350(e->camera);
        A = e->camera->pos;
        switch (c->kind) {
        case 4: case 5: case 6: case 7: {
            Vec3f d = e->camera->target - A;
            B.x = Pitch(d);
            B.y = Yaw(d);
            SetZW(B, 0.0f, 0.0f);
            if (e->flags & 8)
                fn_8020F25C(&B, B.x * lbl_80406F8C, B.y * lbl_80406F8C, B.z * lbl_80406F8C);
            break;
        }
        }
    }
    switch (c->kind) {
    case 1: P[dst].SetValue(A.x); break;
    case 2: P[dst].SetValue(A.y); break;
    case 3: P[dst].SetValue(A.z); break;
    case 4: case 5: case 6: case 7: {
        float a;
        switch (c->kind) {
        case 4: a = B.x; break;
        case 5: a = B.y; break;
        case 6: a = B.z; break;
        case 7: a = B.w; break;
        }
        if (!(e->flags & 8)) {
            // unwrap to within pi of the other end's value
            float step = a < P[src].Value() ? lbl_80406F6C : -lbl_80406F6C;
            while (__builtin_fabsf(a - P[src].Value()) > lbl_80406F68) a += step;
        }
        P[dst].SetValue(a);
        break;
    }
    case 0xc:
        P[dst].SetValue(1.0f / (tanf(ToRad(65.0f) * 0.5f) * 0.07669098f));
        break;
    }
    P[1] = P[0] + (P[3] - P[0]) * 1.0f / 3.0f;
    P[2] = P[0] + (P[3] - P[0]) * 2.0f / 3.0f;
    c->Set(i, P[0]);
    c->Set(i + 1, P[1]);
    c->Set(i + 2, P[2]);
    c->Set(i + 3, P[3]);
}
