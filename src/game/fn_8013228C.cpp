#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" F32 lbl_80406F68;             // pi
extern "C" float atan2f(float, float);     // atan2
struct Xf {
    VS7(a)
    virtual Vec3f Point(const Vec3f& local);   // +0x40
    VS2(b)
    virtual Vec3f Dir(const Vec3f& local);     // +0x58
};
struct Carrier { char p0[0x40]; Mtx33 rot; char p64[0xc]; Vec3f spin; char p7c[0x1c]; GP(Xf) xf; };
struct Player { char p0[0x370]; F32 yaw; char p374[0x40]; F32 turn; };
struct State {
    GP(Player) pl;
    char p4[0x2854];
    S32 attached;
    GP(Carrier) carrier;
    char p2860[8];
    Vec3f pos;
    char p2874[4];
    Vec3f dir, normal, local, fwd;
    F32 turn;
};
extern "C" void fn_8013C474(State* self, Carrier* carrier, Vec3f* pos, Vec3f* out);   // in a3=3 out a4=3
static inline float Y(const Vec3f& v) { return v.y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Player standing on a moving carrier (s+0x285c, attached flag s+0x2858): world position, facing vector, ground
// normal, yaw, vertical speed, carrier velocity and its vertical part from the stored carrier-local values
// (s+0x2878..+0x28a8) through the carrier's transform (carrier+0x98) and matrix. A ground normal that no longer
// points up detaches. Unattached: the stored world values. Returns the attached flag.
extern "C" S32 fn_8013228C(State* s, Vec3f* pos, Vec3f* fwd, Vec3f* nrm, F32* yaw, F32* vy, Vec3f* vel, F32* cvy)
{
    int att = s->attached;
    Xf* xf = 0;
    if (att && s->carrier) {
        xf = s->carrier->xf;
        *nrm = xf->Dir(s->normal);
        if (!(nrm->y >= 1e-6f)) {
            att = 0;
            xf = 0;
        }
    }
    if (xf) {
        *pos = xf->Point(s->local);
        *fwd = xf->Dir(s->fwd);
        Vec3f d = s->dir * s->carrier->rot;
        if (!(Y(d) >= 0.9999f) && !(Y(d) <= -0.9999f)) *yaw = Yaw(d);
        else *yaw = s->pl->yaw;
        Vec3f w = s->carrier->spin * s->carrier->rot;
        *cvy = w.y;
        *vy = w.y + s->turn;
        fn_8013C474(s, s->carrier, pos, vel);
    } else {
        *pos = s->pos;
        *yaw = s->pl->yaw;
        *vy = s->pl->turn;
        Zero(*vel);
        *cvy = 0.0f;
        if (att) {
            *nrm = s->normal;
            *fwd = s->fwd;
        }
    }
    return att;
}
