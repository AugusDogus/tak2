// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Path {
    char pad[0x14];
    VS1(a)                               // 0
    virtual Vec3f At(float t);           // 1
    virtual Vec3f Tangent(float t);      // 2
    virtual float Nearest(Vec3f* p);     // 3
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 * pi
float fn_8018C24C(float, float);         // atan2
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
float fn_80119DF0(float x, float y);     // stick angle
float fn_80140E24(char*, int, int);      // walk speed
char* fn_8026C034();                     // path manager
int fn_8026C1CC(char*, const char*);     // group id by name
int fn_8026C4B0(char*, const char*);     // group exists
Path* fn_8026C52C(char*, Vec3f*, int);   // nearest path of a group
void fn_8026BB30(Path*, int);
}
struct Control {
    char p0[0x128];
    char feet[0x26bc];
    S32 mode;                            // +0x27e4
    F32 scale, yaw, rate;
    S32 turnMode;                        // +0x27f4
    F32 speed, heading;
    char p2800[0x24];
    S32 ground;                          // +0x2824
    GP(char) groundObj;
    S32 surface;                         // +0x282c
    void SetMove(float s, float h) { turnMode = 1; speed = s; heading = h; }
    void SetFacing(float y, float r, float s) { mode = 0; yaw = y; rate = r; scale = s; }
};
struct Actor { char p0[0x34]; Vec3f pos; };
struct Game { char p0[0x38ec]; S32 bearSurface; };
struct Rider {
    GP(Actor) owner;
    char p4[0xec];
    GP(Control) ctl;                     // +0xf0
    char pf4[0xa8];
    S32 canPush;                         // +0x19c
    GP(Actor) target;
    S32 latchA, latchB;                  // +0x1a4
    char p1ac[0x64];
    F32 baseSpeed, forward, side;        // +0x210
};
extern "C" GP(Game) lbl_80404F64;
extern "C" void fn_8013DEC4(Rider*, float, float, float);

static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }

// Steer the frog toward the target while it is tongue-latched (flags +0x19c/+0x1a0): when a world
// target is selected (+0xf0 state: 0x2824 handle, 0x282c world id) turn toward it from the
// scaled input (f1, f2); otherwise pass the input on to fn_8013DEC4; afterwards turn toward the
// follow target.
extern "C" void fn_80159954(Rider* p, float x, float y)
{
    float speed = fn_80140E24(p->ctl->feet, p->ctl->surface, p->ctl->ground);
    if (p->latchA || p->latchB) {
        speed = 0.0f;
        x = 0.0f;
        y = 0.0f;
    }
    if (p->ctl->ground && p->ctl->surface == lbl_80404F64->bearSurface) {
        if (fn_8026C4B0(fn_8026C034(), "bear")) {
            Path* path;
            {
                Vec3f pos = p->owner->pos;
                char* mgr = fn_8026C034();
                path = fn_8026C52C(mgr, &pos, fn_8026C1CC(fn_8026C034(), "bear"));
            }
            if (path) {
                fn_8026BB30(path, 1);
                float t;
                {
                    Vec3f pos = p->owner->pos;
                    t = path->Nearest(&pos);
                }
                Vec3f at = path->At(t);
                Vec3f dir = path->Tangent(t);
                SetY(dir, 0.0f);
                NormFast(dir);
                float yaw = WrapPi(Yaw(dir));
                y = y * p->forward + p->baseSpeed;
                x *= p->side;
                Vec3f move(x, 0.0f, y);
                Vec3f n = move;
                NormFast(n);
                float turn = fn_80119DF0(n.x, n.z);
                float len = move.Length();
                float sn = fn_8018D424(turn);
                float cs = fn_8018D25C(turn);
                Vec3f d(sn, 0.0f, cs);
                float heading = yaw + turn;
                p->ctl->SetMove(len, heading);
                p->ctl->SetFacing(heading, 0.0f, 1.0f);
            }
        }
    } else {
        fn_8013DEC4(p, x, y, speed);
    }
    if (p->canPush) {
        Vec3f d;
        d = p->target->pos - p->owner->pos;
        float a = WrapPi(Yaw(d));
        p->ctl->SetFacing(a, 0.0f, 1.0f);
    }
}
