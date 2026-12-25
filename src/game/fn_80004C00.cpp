#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x41200000 PPC_RET=fn_80119DC0=1,fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0x3f800000 PPC_ARGS=f1=0.5,f2=-0.5
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x41200000 PPC_RETSEQ=fn_80119DC0=1/0 PPC_RET=fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0xc2c80000 PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x42200000 PPC_RETSEQ=fn_80119DC0=0/1 PPC_RET=fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0x42c80000 PPC_ARGS=f1=100.0,f2=-100.0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x40a00000,a1+0x14c=0x44fa0000,a1+0x148=0xc4fa0000 PPC_RET=fn_80119DC0=0,fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0 PPC_ARGS=f1=1.0,f2=1.0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x41a00000,a1+0x144=0x40490fdb,a1+0x140=0xc0490fdb PPC_RET=fn_80119DC0=0,fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0 PPC_ARGS=f1=-2.0,f2=2.0
#include "math/vec.h"

struct Avatar {
    char p0[0x330];
    GP(void) pad;
    char p334[0x5bc4 - 0x334];
    GP(char) bones;
};
// Free-look camera state: angles are around the rest direction, in radians.
struct Look {
    GP(Avatar) avatar;
    char p4[0x140 - 0x4];
    F32 restPitch, restYaw;
    F32 pitch, yaw;
    char p150[0xc];
    F32 zoom;   // 5..40
};
struct Clock { char p0[0x1c]; F32 dt; };
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern Clock lbl_803D525C;
void fn_80119D54(void*, F32*, F32*);
int fn_80119DC0(float, float);
float fn_8018D424(float);    // sinf
float fn_8018D25C(float);    // cosf
char* fn_8021467C(void*, int);
void fn_802174F8(void*, Vec3f*);
void fn_80066874(void);
float fn_800679F0(float);
}

// Reject garbage angles, wrap the others to [-pi, pi].
static inline float Norm(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
// Offset of an angle from `rest`, and the reverse.
static inline float Diff(float rest, float a) { return Norm(a - rest); }
static inline float Add(float rest, float d) { return Norm(rest + d); }
// Clamp the offset to +-45 degrees and apply it to `rest`.
static inline float Limit(float rest, float d) {
    float k = Max(d, lbl_80406F88 * -45.0f);
    k = Min(k, lbl_80406F88 * 45.0f);
    return Add(rest, k);
}

// Turns the view with the stick: within +-45 degrees, 5 to 30 degrees per second depending on zoom.
extern "C" void fn_80004C00(Look* p, float dx, float dy) {
    F32 zx, zy;
    fn_80119D54(p->avatar->pad, &zx, &zy);
    zx = 0.0f;
    if (fn_80119DC0(dx, dy) && fn_80119DC0(zx, zy)) return;

    float lo = lbl_80406F88 * 5.0f;
    float k = (lbl_80406F88 * 30.0f - lo) * (p->zoom - 5.0f) * (1.0f / 35.0f) + lo;
    p->yaw += k * -dx * lbl_803D525C.dt;
    p->pitch += k * -dy * lbl_803D525C.dt;

    p->yaw = Limit(p->restYaw, Diff(p->restYaw, p->yaw));
    p->pitch = Limit(p->restPitch, Diff(p->restPitch, p->pitch));

    Vec3f dir;
    dir.Set(fn_8018D424(p->yaw), fn_8018D424(p->pitch), fn_8018D25C(p->yaw));
    fn_802174F8(fn_8021467C(p->avatar->bones + 0x70, 4), &dir);

    p->zoom -= zy;
    p->zoom = Max(p->zoom, 5.0f);
    p->zoom = Min(p->zoom, 40.0f);
    fn_80066874();
    fn_800679F0(p->zoom);
}
