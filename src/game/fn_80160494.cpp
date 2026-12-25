// ppcdiff-plain: off the entry count is random; the explicit runs set it
// ppcdiff-run: --sane PPC_POKE=a1+0x174=3,a1+0x170=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0x3f000000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000,0x92100060=0x41f00000 PPC_RETF=fn_800F647C=20.0
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0x44fa0000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0xc0e00000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0x40e00000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000
// ppcdiff-run: --sane PPC_POKE=a1+0x174=0
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;           // pi
extern F32 lbl_80406F6C;           // 2 pi
extern F32 lbl_80406F74;           // pi / 4
extern F32 lbl_80406F88;           // degrees to radians
int fn_800F647C(Vec3f*, float, float, F32*);   // heading in degrees from a point to (x, z)
}
template <class T> struct Array { GP(T) data; S32 count; T& operator[](int i) { return data[i]; } };
struct Marker { Vec3f pos; char padc[0x14]; };
struct Player { char pad[0x34]; Vec3f pos; char pad40[0x32c]; F32 yaw; const Vec3f& Pos() const { return pos; } };
struct Tongue { GP(Player) pl; char pad4[0x16c]; Array<Marker> marks; };
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// An angle outside +-1000 (or NaN) counts as 0; the rest is wrapped into [-pi, pi].
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Pick the best target point for the player (*s) among the +0x174 entries (0x20 bytes each) at +0x170: only those
// closer than 15 and within 45 degrees of the player's heading (+0x36c) count; the one with the smallest squared
// distance + angle wins. Returns its index or -1.
extern "C" int fn_80160494(Tongue* s)
{
    int n = s->marks.count;
    float h = WrapPi(s->pl->yaw);
    float best = 3.39e38f;
    int idx = -1;
    for (int i = 0; i < n; i++) {
        float d2 = LenSq(s->marks[i].pos - s->pl->pos);
        if (d2 < 225.0f) {
            F32 ang;
            fn_800F647C(&s->pl->pos, s->marks[i].pos.x, s->marks[i].pos.z, &ang);
            ang = ang * lbl_80406F88;
            float a = Fabs(WrapPi(ang - h));
            if (a < lbl_80406F74) {
                float score = d2 + a;
                if (idx < 0 || score < best) {
                    best = score;
                    idx = i;
                }
            }
        }
    }
    return idx;
}
