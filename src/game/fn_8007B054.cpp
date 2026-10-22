#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Rng { S32 a, b; };
// Target query broadcast to actors: position, range, the hinted target, up to five answers.
struct TargetMsg { Vec3f pos; F32 range; GP(char) hint; GP(char) cand[5]; };
extern "C" {
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F6C;               // 2 pi
extern F32 lbl_80406F88;               // degrees -> radians
extern F32 lbl_80406F8C;               // radians -> degrees
extern Rng lbl_80405F88;
extern char lbl_803D5340[];
void fn_801CA8D4(char*, int, TargetMsg*, int);   // broadcast; answers fill the message: out a3=10 in a3=10f
int fn_800862D4(char*, int);
GP(char)* fn_80086358(char*, int);          // weapon of an ammo type
float fn_8018C24C(float, float);         // atan2
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
float fn_801CDFCC(Rng*, float, float);   // random float in [a, b)
char* fn_80080810(char*, Mtx33*, Vec3f*, Vec3f*, Vec3f*, char*, GP(char)*, Vec3f*, int);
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
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Yaw (degrees) from p toward target t.
static inline float YawDeg(char* t, const Vec3f& p)
{
    Vec3f d = F(Vec3f, t, 0x34) - p;
    d.Normalize();
    return WrapPi(Atan2(d.x, d.z)) * lbl_80406F8C;
}
static inline float YawRad(char* t, const Vec3f& p)
{
    Vec3f d = F(Vec3f, t, 0x34) - p;
    d *= 1.0f / d.Length();
    return Atan2(d.x, d.z);
}
// Aim point 5 units out from pos at yaw a, a quarter unit down.
static inline Vec3f Spread(const Vec3f& pos, float a)
{
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    Vec3f v(0.0f, 0.0f, 5.0f);
    Vec3f r(v.x * c + v.z * s, v.y, v.x * -s + v.z * c);
    Vec3f p = r + pos;
    p.y -= 0.25f;
    return p;
}

// Triple shot for owner o from pos: ask nearby actors for targets (excluding hint), take an ammo
// unit of type 0x25, pick up to three targets at least 25 degrees apart, aim the remaining shots
// in a 120-degree fan (random when there is no target, around the first target, or between two
// targets) and fire the three projectiles of that ammo's weapon.
extern "C" void fn_8007B054(char* o, Vec3f* pos, char* hint)
{
    TargetMsg m;
    m.pos = *pos;
    m.range = 15.0f;
    m.hint = hint;
    for (int i = 4; i >= 0; i--) m.cand[i] = 0;
    fn_801CA8D4(lbl_803D5340, 0x200d1, &m, 0);
    char* inv = o + 0x5c4c;
    if (hint) for (int i = 0; i < 5; i++) if (m.cand[i] == hint) m.cand[i] = 0;
    fn_800862D4(inv, 0x25);
    GP(char)* w = fn_80086358(inv, 0x25);
    char* def = *w;
    char* sel[3];
    for (int i = 2; i >= 0; i--) sel[i] = 0;
    int n = 0;
    float first = 0.0f;
    for (int i = 0; i <= 4 && n <= 2; i++) {
        char* c = m.cand[i];
        if (!c) continue;
        if (n == 0) {
            sel[0] = c;
            n = 1;
            first = YawDeg(c, *pos);
        } else {
            float a = YawDeg(c, *pos);
            if (__builtin_fabsf(a - first) > 25.0f) sel[n++] = c;
        }
    }
    Vec3f tp[3];
    int cnt = 0;
    for (int k = 0; k < 3; k++) {
        if (sel[k]) {
            tp[k] = F(Vec3f, sel[k], 0x34);
            cnt++;
        }
    }
    if (cnt == 0) {
        float base = fn_801CDFCC(&lbl_80405F88, 0.0f, 360.0f) * lbl_80406F88;
        for (int k = 0; k <= 2; k++) {
            tp[k] = Spread(*pos, (float)k * (lbl_80406F88 * 120.0f) + base);
            sel[k] = o;
        }
    } else if (cnt == 1) {
        float base = YawRad(sel[0], m.pos);
        for (int k = 1; k <= 2; k++) {
            tp[k] = Spread(*pos, (float)k * (lbl_80406F88 * 120.0f) + base);
            sel[k] = o;
        }
    } else if (cnt == 2) {
        float a = YawRad(sel[0], m.pos);
        float b = YawRad(sel[1], m.pos);
        tp[2] = Spread(*pos, (a + b) * 0.5f + lbl_80406F88 * 180.0f);
        sel[2] = o;
    }
    Mtx33 rot;
    rot.m[0] = 1.0f; rot.m[1] = 0.0f; rot.m[2] = 0.0f;
    rot.m[3] = 0.0f; rot.m[4] = 1.0f; rot.m[5] = 0.0f;
    rot.m[6] = 0.0f; rot.m[7] = 0.0f; rot.m[8] = 1.0f;
    Vec3f zero(0.0f, 0.0f, 0.0f);
    for (int k = 0; k < 3; k++) {
        if (!sel[k]) continue;
        Vec3f t = tp[k];
        t.y += 0.33f;
        Vec3f d = t - m.pos;
        d *= 1.0f / d.Length();
        Vec3f start = *pos + d * 0.5f;
        start.y = pos->y;
        Vec3f v = d * 10.0f;
        fn_80080810(def, &rot, &start, &v, &zero, o, w, 0, 0);
    }
}
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0;fn_801CA8D4:a3+0x18=0;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0x92630000;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0;fn_801CA8D4:a3+0x1c=0x92610000;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0x92610000;fn_801CA8D4:a3+0x1c=0x92620000;fn_801CA8D4:a3+0x20=0x92630000;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92610000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92610000;fn_801CA8D4:a3+0x18=0x92600000;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0x92620000;fn_801CA8D4:a3+0x24=0x92610000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0x92610000;fn_801CA8D4:a3+0x1c=0x92620000;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
