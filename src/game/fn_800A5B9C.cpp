#include "port/types.h"
#include "math/vec.h"
struct Blast { char p0[8]; Vec3f pos; char p14[0x18 - 0x14]; F32 radius; };
struct Dangle {
    char p0[0x418];
    Vec3f from, to;
};
extern "C" void fn_800A5068(Dangle*, Vec3f);
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Nearest point to p on the segment a..b.
static inline Vec3f Closest(const Vec3f& p, const Vec3f& a, const Vec3f& b)
{
    Vec3f d = b - a;
    float len = d.Ref().Length();
    if (len == 0.0f)
        return a;
    Vec3f n = d.Ref() * (1.0f / len);
    float t = Dot(p - a, n);
    Vec3f r;
    if (!(t >= 0.0f))
        r = a;
    else if (!(t <= len))
        r = b;
    else
        r = a + n * t;
    return r;
}
// Message handler: a blast (0xb0015, sphere) that reaches the rail from..to jolts the prop at the blast's centre.
extern "C" void fn_800A5B9C(Dangle* s, int msg, void* msgData)
{
    if (msg == 0xb0015) {
        Blast* data = (Blast*)msgData;
        float distSq = LenSq(data->pos.Ref().Ref() - Closest(data->pos, s->from, s->to));
        if (!(distSq >= data->radius * data->radius))
            fn_800A5068(s, data->pos);
    }
}
