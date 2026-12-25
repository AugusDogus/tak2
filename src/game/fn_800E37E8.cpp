// ppcdiff_c: frange=4
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Tuning;
extern "C" {
extern F32 lbl_804055D0;                 // gravity
int fn_800E9310(Tuning*);
int fn_800E9350(Tuning*);
int fn_800E93D0(Tuning*, int);
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetDiag(float a, float b, float c) {
        m[0] = a; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = b; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = c;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
// Collision box of the object (at +0x138): bounds and the length of the upper corner.
struct Aabb {
    Vec3f lo, hi;
    Aabb() {}
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};
struct Box {
    S32 kind;
    Aabb b;
    F32 radius;
    void Set(const Aabb& s) {
        b.Set(s.lo, s.hi);
        radius = b.hi.Length();
        Box unused;   // no code, only its stack slot remains
    }
};
static inline float GetZ(const Vec3f& a) { return a.z; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct AxleTuning {                      // 0x40 bytes
    F32 radius, width, radius2, width2;
    F32 f10, inertia, f18;
    char name[0x14];
    S32 table;                           // 0x30
    char p34[0x40 - 0x34];
};
struct Tuning {
    S32 f0;
    F32 width, front, back, bottom, top; // 0x04
    F32 travel;                          // 0x18
    char p1c[0x3c - 0x1c];
    Vec3f centre;                        // 0x3c
    F32 mass, ix, iy, iz;                // 0x48
    char p58[0x8c - 0x58];
    AxleTuning axle[2];                  // 0x8c
    char p10c[0x188 - 0x10c];
};
struct View {                            // one wheel
    F32 lo, hi, start;
    F32 rr, rd, rm, ww, wd, wm;          // 0x0c
    F32 f24, f28, invInertia;            // 0x24
    S32 table;                           // 0x30
    char p34[0x40 - 0x34];
    F32 f40;
    char p44[0x4c - 0x44];
    Vec3f pos;                           // 0x4c
    char p58[0x68 - 0x58];
    F32 load;                            // 0x68
    char p6c[0x8a8 - 0x6c];
    float Load() const { return load; }
    float Z() const { return pos.z; }
    void SetTyre(float r, float w, float r2, float w2, float e)
    {
        rr = r * r;
        rd = r2 * r2 - r * r;
        rm = r2 * r;
        ww = w * w;
        wd = w2 * w2 - w * w;
        wm = w2 * w;
        f40 = e;
    }
    void SetDrive(float a, float inertia, float b, int t)
    {
        f24 = a;
        f28 = b;
        table = t;
        invInertia = 1.0f / inertia;
    }
    void SetTravel(float a, float b, float c)
    {
        lo = a;
        hi = b;
        if (c >= a) start = c;
        else start = a;
    }
};
struct Wheel { S32 f0; View view; };
struct Axle { F32 f0; S32 f4; Wheel wheel[2]; };
struct Object {
    char p0[0x30];
    VS8(a) VS8(b) VS1(c)                 // 0x30 vptr
    virtual void Sync();
};
struct Kart : Object {
    char p34[0x138 - 0x34];
    Box box;                             // 0x138
    char p158[0x19c - 0x158];
    F32 mass, invMass; M33 inertia, invInertia;         // 0x19c, 0x1a0, 0x1a4, 0x1c8
    Vec3f worldCentre; M33 worldRot;                    // 0x1ec, 0x1f8
    char p21c[0x2dc - 0x21c];
    Vec3f centre; M33 rot;                              // 0x2dc, 0x2e8
    char p30c[0x424 - 0x30c];
    S32 f424, f428;
    char p42c[0x438 - 0x42c];
    Tuning tuning;                       // 0x438
    Axle axle[2];                        // 0x5c0
    void SetLocal(const Vec3f& p, const M33& r) { centre = p; rot = r; Sync(); }
    void SetWorld(const Vec3f& p, const M33& r) { worldCentre = p; worldRot = r; Sync(); }
};
// Physical setup of a vehicle (p) from its tuning block (+0x438): collision box, centres, mass and inertia, then the
// tyre, drive and suspension values of its 2 x 2 wheels (static load per axle from the wheel positions).
extern "C" void fn_800E37E8(Kart* p)
{
    M33 id;
    id.SetIdentity();
    Vec3f centre(0.0f, (p->tuning.top + p->tuning.bottom) * 0.5f, (p->tuning.front - p->tuning.back) * 0.5f);
    Vec3f half(p->tuning.width * 0.5f, (p->tuning.top - p->tuning.bottom) * 0.5f, (p->tuning.front + p->tuning.back) * 0.5f);
    Aabb b;
    b.hi = half;
    b.lo = Neg(half);
    p->box.Set(b);
    p->SetLocal(centre, id);
    p->SetWorld(p->tuning.centre, id);
    float mass = p->tuning.mass, ix = p->tuning.ix, iy = p->tuning.iy, iz = p->tuning.iz;
    p->mass = mass;
    p->invMass = 1.0f / mass;
    p->inertia.SetDiag(ix, iy, iz);
    p->invInertia.SetDiag(1.0f / ix, 1.0f / iy, 1.0f / iz);
    p->f424 = fn_800E9310(&p->tuning);
    p->f428 = fn_800E9350(&p->tuning);
    int i;
    for (i = 0; i <= 1; i++) {
        for (int j = 0; j <= 1; j++) {
            p->axle[i].wheel[j].view.SetTyre(p->tuning.axle[i].radius, p->tuning.axle[i].width, p->tuning.axle[i].radius2,
                                             p->tuning.axle[i].width2, p->tuning.axle[i].f10);
            p->axle[i].wheel[j].view.SetDrive(p->axle[i].f0, p->tuning.axle[i].inertia, p->tuning.axle[i].f18,
                                              fn_800E93D0(&p->tuning, i));
        }
    }
    float load[2], z[2], force[2];
    for (i = 0; i <= 1; i++) {
        load[i] = p->axle[i].wheel[0].view.Load();
        z[i] = p->axle[i].wheel[0].view.Z() - GetZ(p->worldCentre);
    }
    float g = lbl_804055D0 * 0.5f;
    float k = p->tuning.mass * g / (z[0] - z[1]);
    force[0] = -z[1] * k / load[0];
    force[1] = z[0] * k / load[1];
    for (i = 0; i <= 1; i++) {
        float lo = -force[i] / p->tuning.axle[i].radius;
        float hi = (p->tuning.bottom + 0.1f) / load[i];
        float start = -p->tuning.travel / load[i];
        p->axle[i].wheel[0].view.SetTravel(lo, hi, start);
        p->axle[i].wheel[1].view.SetTravel(lo, hi, start);
    }
}
