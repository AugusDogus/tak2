// ppcdiff-run: PPC_ARGS=f1=5.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40000000,a2+4=0x3f000000
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40400000,a2+4=0x41200000
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x3f800000,a2+8=0x40400000,a2+4=0x3f000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40000000,a2+4=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.1,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40400000,a2+4=0x41200000
// ppcdiff-run: PPC_ARGS=f1=0.1,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x3f800000,a2+8=0x40400000,a2+4=0x41200000
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40000000,a2+4=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.1,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40000000,a2+4=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40400000,a2+4=0x3f000000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40400000,a2+4=0x41200000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40000000,a2+4=0x3f000000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x3f800000,a2+8=0x40000000,a2+4=0x40000000
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40000000,a2+4=0x41200000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40400000,a2+4=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.1,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40000000,a2+4=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x3f800000,a2+8=0x40000000,a2+4=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40400000,a2+4=0x40000000
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40000000,a2+4=0x3f000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=100.0,f2=1.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x40000000,a2+8=0x40400000,a2+4=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=3.0 PPC_POKE=a1+0x90c=0x3f800000,a1+0x910=0x40000000,a1+0x914=0x40400000,a2+0=0x41a00000,a2+8=0x40400000,a2+4=0x41200000 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Obj;
struct Enemy {
    char p0[0x34];
    Vec3f pos;              // 0x34
    char p40[0x908 - 0x40];
    GP(Obj) target;         // 0x908
    Vec3f goal;             // 0x90c
    const Vec3f& Goal() const { return goal; }
};
struct Blast {
    S32 kind, who;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
    Blast() { kind = 0; who = -1; }
};
struct Wave {
    Vec3f pos;
    F32 height, radius, speed, heading;
    S32 time, f20;
    F32 f24, f28;
};
struct Camera;
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern GP(Camera) lbl_8040572C;               // camera manager
extern char lbl_803D5340[];              // message hub
extern char lbl_8035D210[];              // explosion effect name
extern char lbl_803540B8[];              // explosion sound name
float fn_8018C24C(float, float);         // atan2
int fn_801C0BFC(const char*, Vec3f*, int);    // sound at position
void fn_801CA6EC(void*, int, void*, void*, void*);    // post a message
void fn_801CA81C(void*, int, void*, void*, void*);      // send a message to one object
void fn_80215348(float, float, float, float, float, Camera*, Vec3f);   // camera shake
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }
static inline float Atan2(float x, float z)
{
    float r;
    if (z == 0.0f) {
        if (x == 0.0f) r = 0.0f;
        else if (!(x <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = fn_8018C24C(x, z);
    return r;
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// An enemy's (p) bomb goes off at `at`: camera shake, explosion effect and sound; when the enemy's target point
// (p+0x90c) is within `radius` horizontally and less than 0.5 above the blast, the target (p+0x908) gets the damage
// message 0xb0015; a shock-wave message 0x200c6 (heading from the blast towards the target point) goes to the hub.
extern "C" void fn_800D31D8(Enemy* p, Vec3f* at, float radius, float damage)
{
    PORT_TEMP0(Vec3f, d);
    d = p->goal - *at;
    fn_80215348(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, lbl_8040572C, *at);
    fn_8028D774(lbl_8035D210, at, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    fn_801C0BFC(lbl_803540B8, &p->pos, 0);
    if (!(LenXZ(d) >= radius) && !(p->Goal().y - at->y >= 0.5f)) {
        PORT_TEMP0(Blast, b);
        b.pos = *at;
        b.half = damage;
        b.radius = radius;
        b.power = 0.25f;
        b.on = 1;
        fn_801CA81C(lbl_803D5340, 0xb0015, &b, p, p->target);
    }
    PORT_TEMP0(Wave, w);
    w.pos = *at;
    w.radius = radius;
    w.speed = 362.0f;
    w.height = 1.0f;
    w.time = 0x32;
    w.heading = Yaw(d);
    w.f20 = 0;
    w.f24 = 0.0f;
    w.f28 = 0.0f;
    fn_801CA6EC(lbl_803D5340, 0x200c6, &w, p, 0);
}
