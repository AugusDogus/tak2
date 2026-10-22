#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"

extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern char lbl_803D525C[];  // frame timing; +0x1c = frame time
void fn_80119D54(void*, F32*, F32*);
int fn_80119DC0(float, float);
float fn_8018D424(float);    // sinf
float fn_8018D25C(float);    // cosf
char* fn_8021467C(void*, int);
void fn_802174F8(void*, Vec3f*);
void fn_80066874(void);
float fn_800679F0(float);
}

// Free-look camera: stick input turns the view around its rest direction (+0x144 yaw,
// +0x140 pitch) within +-45 degrees; turn speed scales from 5 to 30 deg with zoom (+0x15c, 5..40).

// Reject garbage angle deltas.
static inline float Sane(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}
static inline float Max(float a, float b) { float r = b; if (a > b) r = a; return r; }
static inline float Min(float a, float b) { float r = b; if (a < b) r = a; return r; }

// Wrap an angle offset, clamp it to [lo, hi] degrees, re-apply it to `rest`.
static inline float Limit(float rest, float d) {
    float deg = lbl_80406F88;
    d = WrapPi(d);
    d = Min(Max(d, deg * -45.0f), deg * 45.0f);
    return WrapPi(Sane(rest + d));
}

extern "C" void fn_80004C00(char* p, float dx, float dy) {
    float zx, zy;
    fn_80119D54(F(void*, F(char*, p, 0x0), 0x330), &zx, &zy);
    float zero = 0.0f;
    zx = zero;
    if (fn_80119DC0(dx, dy) && fn_80119DC0(zx, zy)) return;

    float s = lbl_80406F88;
    float lo = s * 5.0f;
    float k = (s * 30.0f - lo) * (F(float, p, 0x15c) - 5.0f) * (1.0f / 35.0f) + lo;
    char* tm = lbl_803D525C;
    F(float, p, 0x14c) = k * -dx * F(float, tm, 0x1c) + F(float, p, 0x14c);
    F(float, p, 0x148) = k * -dy * F(float, tm, 0x1c) + F(float, p, 0x148);

    F(float, p, 0x14c) = Limit(F(float, p, 0x144), Sane(F(float, p, 0x14c) - F(float, p, 0x144)));
    F(float, p, 0x148) = Limit(F(float, p, 0x140), Sane(F(float, p, 0x148) - F(float, p, 0x140)));

    Vec3f dir;
    float sy = fn_8018D424(F(float, p, 0x14c));
    float sp = fn_8018D424(F(float, p, 0x148));
    float cy = fn_8018D25C(F(float, p, 0x14c));
    dir.x = sy;
    dir.z = cy;
    dir.y = sp;
    fn_802174F8(fn_8021467C(F(char*, F(char*, p, 0x0), 0x5bc4) + 0x70, 4), &dir);

    F(float, p, 0x15c) = F(float, p, 0x15c) - zy;
    F(float, p, 0x15c) = Max(F(float, p, 0x15c), 5.0f);
    F(float, p, 0x15c) = Min(F(float, p, 0x15c), 40.0f);
    fn_80066874();
    fn_800679F0(F(float, p, 0x15c));
}
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x41200000 PPC_RET=fn_80119DC0=1,fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0x3f800000 PPC_ARGS=f1=0.5,f2=-0.5
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x41200000 PPC_RETSEQ=fn_80119DC0=1/0 PPC_RET=fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0xc2c80000 PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x42200000 PPC_RETSEQ=fn_80119DC0=0/1 PPC_RET=fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0x42c80000 PPC_ARGS=f1=100.0,f2=-100.0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x40a00000,a1+0x14c=0x44fa0000,a1+0x148=0xc4fa0000 PPC_RET=fn_80119DC0=0,fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0 PPC_ARGS=f1=1.0,f2=1.0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x92500330=0x92510000,0x92505bc4=0x92520000,0x803D5278=0x3d4ccccd,a1+0x144=0,a1+0x140=0,a1+0x14c=0,a1+0x148=0,a1+0x15c=0x41a00000,a1+0x144=0x40490fdb,a1+0x140=0xc0490fdb PPC_RET=fn_80119DC0=0,fn_8021467C=0x92600000 PPC_AFTER=fn_80119D54:a3+0=0 PPC_ARGS=f1=-2.0,f2=2.0
