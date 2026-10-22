#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
struct LaunchMsg { Vec3f pos; F32 yaw; F32 pitch; F32 speed; F32 speed2; F32 speed2b; F32 a; F32 b; S32 result; S32 pad; };
extern "C" {
extern TypeId lbl_803C5D5C[];
extern char lbl_803D5340[];
extern F32 lbl_80406F88;
extern F32 lbl_80406F68;
float fn_8018C24C(float, float);
void fn_801CA6EC(char*, int, LaunchMsg*, char*, int);   // in a3=12f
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
// Bounce pad: send the owning player the launch message 0x2012f with a speed scaled to its
// distance from the pad and the heading/pitch of the pad's velocity (owns its literals).
extern "C" void fn_8007FFC0(char* o)
{
    char* p = F(char*, o, 0x374);
    if ((*(S32*)p & lbl_803C5D5C[0].mask) != lbl_803C5D5C[0].val) return;
    Vec3f* me = &F(Vec3f, o, 0x34);
    Vec3f d = F(Vec3f, p, 0x34) - *me;
    float spd = d.Length() * 0.25f;
    spd = spd + spd;
    LaunchMsg m;
    m.pos = *me;
    m.speed2b = spd * spd;
    m.pad = 0;
    m.result = 0;
    m.speed = spd;
    m.speed2 = spd * spd;
    Vec3f* v = &F(Vec3f, o, 0x64);
    m.yaw = Atan2(v->x, v->z);
    float up = -v->y;
    m.pitch = Atan2(up, fn_8018CF54(v->x * v->x + v->z * v->z));
    float half = 0.5f;
    m.b = lbl_80406F88 * 20.0f * half;
    m.a = lbl_80406F88 * 90.0f * half;
    fn_801CA6EC(lbl_803D5340, 0x2012f, &m, o, 0);
}
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0x3f800000,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0xbf800000,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0,a1+0x68=0,a1+0x6c=0x3f800000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x64=0xbf800000,a1+0x68=0x3f000000,a1+0x6c=0x3f800000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,0x92600000=0x2055
