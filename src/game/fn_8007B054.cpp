#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
struct Rng { S32 a, b; };
struct Weapon;
struct Actor {
    char pad0[0x34]; Vec3f pos;
    const Vec3f& Pos() const { return pos; }
};
// Target query broadcast to actors: position, range, the hinted target, up to five answers.
struct TargetMsg { Vec3f pos; F32 range; GP(Actor) hint; GP(Actor) cand[5]; };
extern "C" {
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F6C;               // 2 pi
extern F32 lbl_80406F88;               // degrees -> radians
extern F32 lbl_80406F8C;               // radians -> degrees
extern Rng lbl_80405F88;
extern char lbl_803D5340[];
void fn_801CA8D4(char*, int, TargetMsg*, int);   // broadcast; answers fill the message: out a3=10 in a3=10f
int fn_800862D4(char*, int);
GP(Weapon)* fn_80086358(char*, int);     // weapon of an ammo type
float fn_8018C24C(float, float);         // atan2
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
float fn_801CDFCC(Rng*, float, float);   // random float in [a, b)
int fn_80080810(Weapon*, Mtx33*, Vec3f*, Vec3f*, Vec3f*, Actor*, GP(Weapon)*, int, int);
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Rad(float d) { return d * lbl_80406F88; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct Mat3 : Mtx33 {
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
// Triple shot for owner o from pos: ask nearby actors for targets (excluding hint), take an ammo
// unit of type 0x25, pick up to three targets at least 25 degrees apart, aim the remaining shots
// in a 120-degree fan (random when there is no target, around the first target, or between two
// targets) and fire the three projectiles of that ammo's weapon.
extern "C" void fn_8007B054(Actor* o, Vec3f* pos, Actor* hint)
{
    TargetMsg m;
    Mat3 rot;
    Vec3f dir;
    Vec3f spin;
    Vec3f start;
    Vec3f aim;
    Vec3f v;
    int i;
    float a;
    m.pos = *pos;
    m.range = 15.0f;
    m.hint = hint;
    for (i = 0; i < 5; i++) m.cand[i] = 0;
    fn_801CA8D4(lbl_803D5340, 0x200d1, &m, 0);
    char* inv = (char*)o + 0x5c4c;
    if (hint) {
        for (i = 0; i < 5; i++) {
            if (m.cand[i] == hint) m.cand[i] = 0;
        }
    }
    Actor* sel[3];
    Vec3f tp[3];
    spin.x = 0.0f; spin.y = 0.0f; spin.z = 0.0f;
    rot.SetIdentity();
    fn_800862D4(inv, 0x25);
    GP(Weapon)* w = fn_80086358(inv, 0x25);
    Weapon* def = *w;
    for (i = 0; i < 3; i++) sel[i] = 0;
    float first;
    int n;
    for (i = 0, n = 0; i < 5 && n < 3; i++) {
        if (m.cand[i]) {
            if (n == 0) {
                sel[n++] = m.cand[i];
                v = m.cand[i]->Pos() - *pos;
                v.Normalize();
                first = Atan2(v.x, v.z);
                first = WrapPi(first) * lbl_80406F8C;
            } else if (n < 3) {
                v = m.cand[i]->Pos() - *pos;
                v.Normalize();
                a = Atan2(v.x, v.z);
                a = WrapPi(a) * lbl_80406F8C;
                if (__builtin_fabsf(a - first) > 25.0f) sel[n++] = m.cand[i];
            }
        }
    }
    int cnt = 0;
    for (i = 0; i < 3; i++) {
        if (sel[i]) {
            tp[i] = sel[i]->pos;
            cnt++;
        }
    }
    if (cnt < 3) {
        if (cnt == 0) {
            a = fn_801CDFCC(&lbl_80405F88, 0.0f, 360.0f) * lbl_80406F88;
            for (i = 0; i < 3; i++) {
                v.Set(0.0f, 0.0f, 5.0f);
                rot.SetRotY((float)i * Rad(120.0f) + a);
                v = v * rot;
                v = v + *pos;
                v.y -= 0.25f;
                tp[i] = v;
                sel[i] = o;
            }
        } else if (cnt == 1) {
            v = sel[0]->Pos() - m.pos;
            NormFast(v);
            a = Atan2(v.x, v.z);
            for (i = 1; i < 3; i++) {
                v.Set(0.0f, 0.0f, 5.0f);
                rot.SetRotY((float)i * Rad(120.0f) + a);
                v = v * rot;
                v = v + *pos;
                v.y -= 0.25f;
                tp[i] = v;
                sel[i] = o;
            }
        } else if (cnt == 2) {
            v = sel[0]->Pos() - m.pos;
            NormFast(v);
            a = Atan2(v.x, v.z);
            v = sel[1]->Pos() - m.pos;
            NormFast(v);
            a += Atan2(v.x, v.z);
            a *= 0.5f;
            a += Rad(180.0f);
            v.Set(0.0f, 0.0f, 5.0f);
            rot.SetRotY(a);
            v = v * rot;
            v = v + *pos;
            v.y -= 0.25f;
            tp[2] = v;
            sel[2] = o;
        }
    }
    rot.SetIdentity();
    for (i = 0; i < 3; i++) {
        if (sel[i]) {
            aim = tp[i];
            aim.y += 0.33f;
            dir = aim - m.pos;
            NormFast(dir);
            start = *pos + dir * 0.5f;
            start.y = pos->y;
            dir = dir * 10.0f;
            fn_80080810(def, &rot, &start, &dir, &spin, o, w, 0, 0);
        }
    }
}
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0;fn_801CA8D4:a3+0x18=0;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0x92630000;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0;fn_801CA8D4:a3+0x1c=0x92610000;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92990000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0x92610000;fn_801CA8D4:a3+0x1c=0x92620000;fn_801CA8D4:a3+0x20=0x92630000;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92610000 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92610000;fn_801CA8D4:a3+0x18=0x92600000;fn_801CA8D4:a3+0x1c=0;fn_801CA8D4:a3+0x20=0x92620000;fn_801CA8D4:a3+0x24=0x92610000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0 PPC_POKE=0x92500000=0,0x92500004=0,0x92500008=0,0x92600034=0x41200000,0x92600038=0,0x9260003c=0,0x92610034=0,0x92610038=0,0x9261003c=0x41200000,0x92620034=0xc1200000,0x92620038=0,0x9262003c=0,0x92630034=0x41200000,0x92630038=0,0x9263003c=0x3f800000 PPC_AFTER=fn_801CA8D4:a3+0x14=0x92600000;fn_801CA8D4:a3+0x18=0x92610000;fn_801CA8D4:a3+0x1c=0x92620000;fn_801CA8D4:a3+0x20=0;fn_801CA8D4:a3+0x24=0 PPC_SEEDSTUB=1
