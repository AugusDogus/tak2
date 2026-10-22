#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS3(a) virtual void Tick(); };
extern "C" {
extern const F32 lbl_8037DC64[];
float fn_8018CF54(float);
}
extern "C" void fn_80207E18(char* o)
{
    Vec3f& v = F(Vec3f, o, 0x148);
    Vec3f sq(v.x * v.x, v.y * v.y, v.z * v.z);
    float dsq = sq.x + sq.y + sq.z;
    Vec3f& a = F(Vec3f, o, 0x2c4);
    float m = a.z;
    if (!(a.y <= m))
        m = a.y;
    float mx = m;
    if (!(a.x <= m))
        mx = a.x;
    float r = F(float, o, 0x3a0) * mx;
    float r2 = r * r;
    float big = r2;
    if (!(dsq <= r2))
        big = dsq;
    F(float, F(char*, o, 0x80), 0x5c) = fn_8018CF54(big);
    char* e = F(char*, o, 0x80);
    if (F(unsigned char, e, 1) & 0x20) {
        F(Anim*, e, 0x78)->Tick();
    } else {
        float K = lbl_8037DC64[0];
        char* t;
        if (!(F(unsigned short, e, 2) & 4))
            t = F(char*, e, 0x78);
        else {
            char* mm = F(char*, e, 0x78);
            if (!(K >= F(float, mm, 8)))
                t = F(char*, mm, 0);
            else if (!(K >= F(float, mm, 0xc)))
                t = F(char*, mm, 4);
            else
                t = F(char*, mm, 8);
        }
        if (t) {
            Vec3f pv = F(Vec3f, t, 4);
            F32* M = (F32*)(e + 0x10);
            Vec3f p(pv.x * M[0] + pv.y * M[4] + pv.z * M[8] + M[12],
                    pv.x * M[1] + pv.y * M[5] + pv.z * M[9] + M[13],
                    pv.x * M[2] + pv.y * M[6] + pv.z * M[10] + M[14]);
            F(Vec3f, e, 0x50) = p;
            float rr = F(float, e, 0x5c);
            Vec3f lo(F(float, e, 0x50) - rr, F(float, e, 0x54) - rr, F(float, e, 0x58) - rr);
            F(Vec3f, e, 0x60) = lo;
            Vec3f hi(F(float, e, 0x50) + rr, F(float, e, 0x54) + rr, F(float, e, 0x58) + rr);
            F(Vec3f, e, 0x6c) = hi;
        }
    }
}
