#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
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
// Launch pad: send the owning player the launch message (position, heading/pitch of the velocity,
// speeds and angles); remember the accepted result (owns its literals).
extern "C" void fn_8007FDD0(char* o)
{
    if ((*F(S32*, o, 0x374) & lbl_803C5D5C[0].mask) != lbl_803C5D5C[0].val) return;
    LaunchMsg m;
    float d270 = lbl_80406F88 * 270.0f;
    float spd = 20.0f;
    float dspd = lbl_80406F88 * spd;
    float half = 0.5f;
    m.a = d270 * half;
    m.b = dspd * half;
    m.pos = F(Vec3f, o, 0x34);
    m.speed2b = spd * spd;
    m.pad = 0;
    m.result = 0;
    m.speed = spd;
    m.speed2 = spd * spd;
    Vec3f* v = &F(Vec3f, o, 0x64);
    m.yaw = Atan2(v->x, v->z);
    float up = -v->y;
    m.pitch = Atan2(up, fn_8018CF54(v->x * v->x + v->z * v->z));
    fn_801CA6EC(lbl_803D5340, 0x2012e, &m, o, 0);
    F(int, o, 0x3dc) = m.result;
}
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,a1+0x64=0,a1+0x68=0,a1+0x6c=0 PPC_AFTER=fn_801CA6EC:a3+0x28=0x92700000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,a1+0x64=0,a1+0x68=0x3f800000,a1+0x6c=0 PPC_AFTER=fn_801CA6EC:a3+0x28=0x92700000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,a1+0x64=0,a1+0x68=0xbf800000,a1+0x6c=0 PPC_AFTER=fn_801CA6EC:a3+0x28=0x92700000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0 PPC_AFTER=fn_801CA6EC:a3+0x28=0x92700000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,a1+0x64=0,a1+0x68=0,a1+0x6c=0x3f800000 PPC_AFTER=fn_801CA6EC:a3+0x28=0x92700000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,a1+0x64=0xbf800000,a1+0x68=0x3f000000,a1+0x6c=0x3f800000 PPC_AFTER=fn_801CA6EC:a3+0x28=0x92700000
// ppcdiff-run: PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,a1+0x374=0x92600000,0x92600000=0x1055,0x92600000=0x2055
