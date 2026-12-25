// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801C0D14=0
// ppcdiff-run: PPC_POKE=a1+0xa5c=2
// ppcdiff-run: PPC_POKE=a1+0xa5c=2 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Skin { char pad0[0xb]; U8 surface; };
struct Model { char pad0[0xf0]; GP(Skin) skin; };
struct Player {
    char pad0[0x80];
    GP(Model) model;                     // +0x80
    char pad84[0x5bc4 - 0x84];
    GP(char) camera;                     // +0x5bc4
};
struct Ride {
    GP(Player) player;
    char pad4[0x978 - 4];
    S32 slide, slide2, carve;            // +0x978 sound handles
    char pad984[0x9e0 - 0x984];
    F32 roll, friction, maxSpeed;        // +0x9e0
    char pad9ec[0xa5c - 0x9ec];
    S32 mode;                            // +0xa5c
    char pada60[0xbec - 0xa60];
    Vec3f vel;                           // +0xbec
    char padbf8[0xc1c - 0xbf8];
    Vec3f normal;                        // +0xc1c
};
extern "C" {
Vec3f fn_80171170(Ride*);                // position
Vec3f fn_801711D0(Ride*);                // heading
Vec3f fn_80171310(Ride*, int);           // world velocity
int fn_801C0BA4(const char*, Player*, int);
int fn_801C0D14(S32);
int fn_801C0BD0(const char*, Player*, float, float, S32*);
char* fn_8021467C(char*, int);
void fn_80106A60(char*);
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void AddZ(Vec3f& v, float z) { v.z += z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Ride in the air: unless on surface 6, while falling (vel.y < 0) the direction along the slope below (cross of up and
// the ground normal, or the ride's side axis on flat ground) steers the sideways and forward speeds by the falling
// speed; in mode 2 the sideways speed only grows by a fifth of it. Then the landing sound is stopped, the three glide
// loops are started if silent and the camera mode 14 is reset.
extern "C" void fn_80176A30(Ride* s)
{
    if (s->player->model->skin->surface != 6) {
        Vec3f up, side, dir, vel, fwd, c;
        side = fn_80171170(s);
        fwd = fn_801711D0(s);
        vel = fn_80171310(s, 0);
        if (!(Dot(vel, vel) >= 0.001f)) vel = side;
        else NormFast(vel);
        if (!(Y(s->vel) >= 0.0f)) {
            up.Set(0.0f, 1.0f, 0.0f);
            if (s->mode == 2) {
                if (!(s->vel.x < 0.0f)) s->vel.x += __builtin_fabsf(Y(s->vel)) * 0.2f;
                else s->vel.x -= __builtin_fabsf(Y(s->vel)) * 0.2f;
            } else {
                float k;
                if (!(Dot(s->normal, up) <= 0.995f)) {
                    if (!(s->vel.x < 0.0f)) dir = side;
                    else dir = Neg(side);
                    k = 0.2f;
                } else {
                    c = Cross(up, s->normal);
                    dir = Cross(c, s->normal);
                    k = Dot(vel, dir);
                }
                float a = __builtin_fabsf(Dot(side, dir));
                float b = __builtin_fabsf(Dot(fwd, dir));
                k *= __builtin_fabsf(Y(s->vel));
                float sum = a + b;
                if (!(sum <= 0.001f)) {
                    float inv = 1.0f / sum;
                    a *= inv;
                    b *= inv;
                    a *= k;
                    b *= k;
                    if (s->mode != 2) {
                        if (!(a <= 0.0f)) {
                            if (!(Dot(side, dir) >= 0.0f)) a = -a;
                        } else if (!(Dot(side, dir) <= 0.0f)) a = -a;
                    }
                    s->vel.x += a;
                    if (s->vel.x > s->maxSpeed) s->vel.x = s->maxSpeed;
                    else if (!(s->vel.x >= -s->maxSpeed)) s->vel.x = -s->maxSpeed;
                    if (s->mode != 2) {
                        if (!(b <= 0.0f)) {
                            if (!(Dot(fwd, dir) >= 0.0f)) b = -b;
                        } else if (!(Dot(fwd, dir) <= 0.0f)) b = -b;
                        if (!(b <= 10.0f)) b = 10.0f;
                        if (!(b >= -10.0f)) b = -10.0f;
                        AddZ(s->vel, b);
                    }
                }
            }
        }
    }
    s->roll = 0.0f;
    fn_801C0BA4("landing", s->player, 0);
    if (!fn_801C0D14(s->slide)) fn_801C0BD0("powder_L", s->player, 0.25f, 0.0f, &s->slide);
    if (!fn_801C0D14(s->slide2)) fn_801C0BD0("Rock_grind", s->player, 0.25f, 0.0f, &s->slide2);
    if (!fn_801C0D14(s->carve)) fn_801C0BD0("glide_L", s->player, 0.0f, 0.0f, &s->carve);
    fn_80106A60(fn_8021467C(s->player->camera + 0x70, 0xe));
}
