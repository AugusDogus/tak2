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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
struct Blast { S32 w0; S32 owner; F32 x, y, z; F32 damage; F32 radius; F32 k; S32 one; };
struct Shock { F32 x, y, z; F32 one; F32 radius; F32 speed; F32 heading; S32 time; S32 w20; F32 f24, f28; };
extern "C" {
extern const F32 lbl_80406F68;                 // pi
extern char* const lbl_8040572C;               // camera manager
extern char lbl_803D5340[];              // message hub
extern char lbl_8035D210[];              // explosion effect name
extern char lbl_803540B8[];              // explosion sound name
float fn_8018C24C(float, float);         // atan2
float fn_8018CF54(float);                // sqrt
void fn_801C0BFC(char*, Vec3f*, int);    // sound at position
void fn_801CA6EC(void*, int, Shock*, void*, void*);    // in a3=11   (post a message)
void fn_801CA81C(void*, int, Blast*, void*, U32);      // in a3=9    (send a message to one object)
void fn_80215348(float, float, float, float, float, void*, Vec3f*);   // in a2=3   (camera shake)
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
}
// An enemy's (p) bomb goes off at `at`: camera shake, explosion effect and sound; when the enemy's target point
// (p+0x90c) is within `radius` horizontally and less than 0.5 above the blast, the target (p+0x908) gets the damage
// message 0xb0015; a shock-wave message 0x200c6 (heading from the blast towards the target point) goes to the hub.
extern "C" void fn_800D31D8(char* p, Vec3f* at, float radius, float damage)
{
    float dx = F(F32, p, 0x90c) - at->x, dz = F(F32, p, 0x914) - at->z;
    PORT_TEMP(Vec3f, c)(at->x, at->y, at->z);
    fn_80215348(0.75f, 0.20000000298023224f, 20.0f, 3.0f, 15.0f, lbl_8040572C, &c);
    fn_8028D774(lbl_8035D210, at, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    fn_801C0BFC(lbl_803540B8, (Vec3f*)(p + 0x34), 0);
    volatile float zz = dz * dz;
    float dist = fn_8018CF54(dx * dx + zz);
    if (!OGe(dist, radius) && !OGe(F(F32, p, 0x910) - at->y, 0.5f)) {
        PORT_TEMP0(Blast, b);
        b.w0 = 0;
        b.owner = -1;
        b.x = at->x;
        b.z = at->z;
        b.y = at->y;
        b.k = 0.25f;
        b.damage = damage;
        b.one = 1;
        b.radius = radius;
        fn_801CA81C(lbl_803D5340, 0xb0015, &b, p, F(U32, p, 0x908));
    }
    PORT_TEMP0(Shock, w);
    w.x = at->x;
    w.y = at->y;
    w.z = at->z;
    w.radius = radius;
    w.speed = 362.0f;
    w.one = 1.0f;
    w.time = 0x32;
    float ang;
    if (dz == 0.0f) {
        if (dx == 0.0f)
            ang = 0.0f;
        else if (!OLe(dx, 0.0f))
            ang = lbl_80406F68 * 0.5f;
        else
            ang = -lbl_80406F68 * 0.5f;
    } else {
        ang = fn_8018C24C(dx, dz);
    }
    w.heading = ang;
    w.w20 = 0;
    w.f28 = 0.0f;
    w.f24 = 0.0f;
    fn_801CA6EC(lbl_803D5340, 0x200c6, &w, p, 0);
}
