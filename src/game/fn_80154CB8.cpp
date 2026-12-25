// ppcdiff: vfill=3 vstk=0   (virtual calls returning Vec3f: the stub fills the return slot; slot contents before the call differ by layout)
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+8=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+8=0x92610000,0x92610034=0x3f800000,0x92610038=0x40000000,0x9261003c=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+8=0x92610000,0x92610034=0xc0800000,0x92610038=0x40000000,0x9261003c=0x40400000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rail {
    char pad[0x14];
    VS1(a)
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
    virtual float Nearest(Vec3f* p);     // +0x20
    VS5(b)
    virtual void Slot9(float);           // +0x50
};
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
};
struct ItemUse {
    GP(Rail) rail;
    S32 f4;
    GP(Actor) pl;
};
extern "C" {
void fn_8026BB30(Rail*, int);
int fn_8028D774(const char* name, Vec3f* pos, Vec3f* dir, int, int, float, float, int, float, float, int, int, int, int);  // spawn effect
void fn_801BDB48(Vec3f*, int, float);
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Swap(F32& a, F32& b) { float t = b; b = a; a = t; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(a.y * b.z - b.y * a.z, -(a.x * b.z - b.x * a.z), a.x * b.y - b.x * a.y);
    return r;
}
// Rail approach: drops markers on the rail (s+0) at the point nearest the player (s+8) and 2 units either side, and
// tells on which side of the rail's forward direction the player stands: returns 1 when (near - player) x
// (ahead - player) points down or is flat (also when there is no rail).
extern "C" int fn_80154CB8(ItemUse* s)
{
    int side = 1;
    if (s->rail) {
        fn_8026BB30(s->rail, 0);
        float t;
        {
            PORT_TEMP(Vec3f, at)(s->pl->pos);
            t = s->rail->Nearest(&at);
        }
        PORT_TEMP(Vec3f, p)(s->rail->Point(t));
        Vec3f d1 = p - s->pl->pos;
        PORT_TEMP(Vec3f, q)(s->rail->Point(t + 2.0f));
        Vec3f d2 = q - s->pl->pos;
        // tangents with x and z exchanged, as the marker effect wants them
        PORT_TEMP(Vec3f, a)(s->rail->Tangent(t));
        Swap(a.z, a.x);
        fn_8028D774("WarpMast", &p, &a, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        PORT_TEMP(Vec3f, b)(s->rail->Tangent(t + 2.0f));
        Swap(b.z, b.x);
        fn_8028D774("WarpMast", &q, &b, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        PORT_TEMP(Vec3f, r)(s->rail->Point(t - 2.0f));
        PORT_TEMP(Vec3f, c)(s->rail->Tangent(t - 2.0f));
        Swap(c.z, c.x);
        fn_8028D774("WarpMast", &r, &c, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        s->rail->Slot9(0.25f);
        fn_801BDB48(&p, 6, 0.2f);
        fn_801BDB48(&q, 6, 0.2f);
        fn_801BDB48(&r, 6, 0.2f);
        Vec3f n = Cross(d1, d2);
        return n.y <= 0.0f;
    }
    return side;
}
