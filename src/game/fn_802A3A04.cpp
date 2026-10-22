#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+8=0x00040000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+8=0x00240000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Seg { Vec3f a, b; };
extern "C" {
extern const F32 lbl_803840E8[];
extern const F32 lbl_803840EC[];
Vec3f fn_8023BE98(void*, int);
Vec3f fn_8023BF5C(void*, int);
void fn_802A3DD8(void*, float, Seg*);  // in a2=6 (integer args only)
}
static inline Vec3f Lerp(const Vec3f& p, const Vec3f& q, float t)
{
    Vec3f d(q.x - p.x, q.y - p.y, q.z - p.z);
    Vec3f s(d.x * t, d.y * t, d.z * t);
    return Vec3f(p.x + s.x, p.y + s.y, p.z + s.z);
}
extern "C" void fn_802A3A04(char* o, float dt)
{
    Seg s;
    unsigned kind = F(unsigned short, o, 8) & 3;
    if (kind == 1) {
        s.a = **(GP(Vec3f)*)((char*)o + 0x20);
        s.b = **(GP(Vec3f)*)((char*)o + 0x24);
    } else if (kind == 0) {
        if (F(unsigned short, o, 8) & 0x20) {
            s.a = fn_8023BE98(F(void*, o, 0x10), F(unsigned char, o, 0x17));
            s.b = fn_8023BF5C(F(void*, o, 0x10), F(unsigned char, o, 0x17));
        } else {
            s.a = fn_8023BF5C(F(void*, o, 0x10), F(unsigned char, o, 0x17));
            s.b = fn_8023BE98(F(void*, o, 0x10), F(unsigned char, o, 0x17));
        }
        if (F(unsigned short, o, 8) & 0x40) {
            Vec3f a0 = s.a;
            Vec3f b0 = s.b;
            float zero = lbl_803840E8[0];
            float t1 = F(float, o, 0x18);
            if (t1 != zero)
                s.a = Lerp(a0, b0, t1);
            float t2 = F(float, o, 0x1c);
            if (t2 != zero)
                s.b = Lerp(a0, b0, t2);
        }
        if (F(unsigned short, o, 8) & 0x800) {
            float K = lbl_803840EC[0];
            Vec3f sum(s.a.x + s.b.x, s.a.y + s.b.y, s.a.z + s.b.z);
            Vec3f mid(sum.x * K, sum.y * K, sum.z * K);
            Vec3f d(s.a.x - s.b.x, s.a.y - s.b.y, s.a.z - s.b.z);
            Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
            float len = fn_8018CF54(sq.x + sq.y + sq.z);
            len = len * K;
            s.a = mid;
            s.a.y = s.a.y - len;
            s.b = mid;
            s.b.y = s.b.y + len;
        }
    }
    fn_802A3DD8(o, dt, &s);
}
