#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId lbl_803C5D5C[];
extern char lbl_803D5340[];
extern F32 lbl_80406F88;               // degrees -> radians
extern F32 lbl_80406F68;               // pi
float fn_8018C24C(float, float);       // atan2
struct Seek;
void fn_801CA6EC(char*, int, Seek*, char*, int);   // in a3=12f
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float HalfAngle(float deg) { return lbl_80406F88 * deg * 0.5f; }
static inline float Yaw(char* o) { const Vec3f* v = &F(Vec3f, o, 0x64); return Atan2(v->x, v->z); }
static inline float Pitch(char* o) { const Vec3f* v = &F(Vec3f, o, 0x64); return Atan2(-v->y, fn_8018CF54(v->x * v->x + v->z * v->z)); }
struct Seek {
    Vec3f pos; F32 yaw; F32 pitch; F32 range; F32 best; F32 hyst; F32 yawCone; F32 pitchCone; S32 cur; S32 sticky;
};
// Bounce pad: send the owning player the launch message 0x2012f with a speed scaled to its
// distance from the pad and the heading/pitch of the pad's velocity (owns its literals).
extern "C" void fn_8007FFC0(char* o)
{
    char* p = F(char*, o, 0x374);
    if ((*(S32*)p & lbl_803C5D5C[0].mask) != lbl_803C5D5C[0].val) return;
    Seek m;
    const Vec3f& q = F(Vec3f, o, 0x34);
    float range = (F(Vec3f, p, 0x34) - q).Length() * 0.25f;
    range = range + range;
    m.pos = F(Vec3f, o, 0x34);
    m.cur = 0;
    m.range = range;
    m.best = range * range;
    m.hyst = range * range;
    m.sticky = 0;
    m.yaw = Yaw(o);
    m.pitch = Pitch(o);
    m.yawCone = HalfAngle(90.0f);
    m.pitchCone = HalfAngle(20.0f);
    fn_801CA6EC(lbl_803D5340, 0x2012f, &m, o, 0);
}
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0x3f800000,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0xbf800000,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0x3f800000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0xbf800000,a1+0x68=0x3f000000,a1+0x6c=0x3f800000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,0x92600000=0x2055
