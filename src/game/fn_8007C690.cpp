#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
extern "C" TypeId kClass_Fighter[];
struct Kind { GP(S32) type; char pad4[0xc - 4]; S32 deflected; };
struct Rot { F32 m[9]; Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); } };
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; NormFast(Self(r)); return r; }
// Deflection test against a guarding actor (type 0x2b deflects kinds 0x24-0x26 and 0x28 coming from
// its front; type 0x32 deflects everything).
extern "C" void fn_8007C690(char* o, void* a, S32* t)
{
    if (!t || (*t & kClass_Fighter[0].mask) != kClass_Fighter[0].val) return;
    int kind = *F(Kind*, o, 0x34c)->type;
    if (t[0x1fc / 4] == 0x2b) {
        switch (kind) {
        case 0x24: case 0x25: case 0x26: case 0x28: {
            Vec3f fwd;
            Vec3f dir;
            Vec3f& v = F(Vec3f, o, 0x64);
            dir = Vec3f(-v.x, -v.y, -v.z);
            dir.Normalize();
            fwd = Unit(((Rot*)((char*)t + 0x40))->Row(2));
            if (!((fwd * dir).Ref().Sum() <= 0.0f)) F(Kind*, o, 0x34c)->deflected = 1;
            break;
        }
        }
    } else if (t[0x1fc / 4] == 0x32)
        F(Kind*, o, 0x34c)->deflected = 1;
}
