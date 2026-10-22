// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0 PPC_RETF=fn_801CDFCC=0.25
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=3,0x9220000c=0x92300000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=3,0x9220000c=0x92300000,0x9220006c=0,0x9220003c=0x92400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=1,0x9220000c=0x92300000,0x92300028=0x3f800000,0x9230002c=0x40000000,0x92300030=0x40400000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=1,0x9220000c=0x92300000,0x92300028=0x40000000,0x9230002c=0x40000000,0x92300030=0x40400000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=1,0x9220000c=0x92300000,0x92300028=0x3f000000,0x9230002c=0x40000000,0x92300030=0x40400000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,0x9220006c=0x3f800000,0x9220003c=0x92400000
// ppcdiff-run: PPC_ARGS=a2=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_80405F88;                 // random number state
extern F32 lbl_80406F68;                 // pi
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in [lo, hi)
float fn_8018C24C(float, float);         // atan2
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
float fn_8018CF54(float);                // sqrt
void fn_8009BF00(Vec3f*, Vec3f*, U32, float, int);   // in a1=3 a2=3
extern char lbl_8035A2B0[];              // "plant_feathers"
void fn_801C0974(const char*, int);       // play a sound by name
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
#define RND(a, b) fn_801CDFCC(&lbl_80405F88, (a), (b))
// Spawn n feather puffs for emitter p. With a path object (p+0xa0) each starts at the path's last point and flies
// along the direction from the emitter to it, turned by a random 2..4 radians about y, at a random speed 2..3;
// otherwise it starts in a box around and just below p with a random velocity.
extern "C" void fn_8009F410(char* p, int n)
{
    fn_801C0974(lbl_8035A2B0, 0);
    if (n <= 0)
        return;
    do {
        PORT_TEMP0(Vec3f, dir);
        PORT_TEMP0(Vec3f, pos);
        float sg = 1.0f;
        if (F(GP(char), p, 0xa0) != 0) {
            char* c = F(GP(char), F(GP(char), p, 0xa0), 0);
            char* pt = F(GP(char), c, 0xc) + (F(S32, c, 8) - 1) * 0x34;
            pos.x = F(F32, pt, 0x28);
            pos.y = F(F32, pt, 0x2c);
            pos.z = F(F32, pt, 0x30);
            float dx = pos.x - F(F32, p, 0x34), dy = pos.y - F(F32, p, 0x38), dz = pos.z - F(F32, p, 0x3c);
            float inv = 1.0f / fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
            dx = Mulf(dx, inv);
            dz = Mulf(dz, inv);
            dy = Mulf(dy, inv);
            float ang;
            if (dz == 0.0f) {
                if (dx == 0.0f)
                    ang = 0.0f;
                else if (!OLe(dx, 0.0f))
                    ang = lbl_80406F68 * 0.5f;
                else
                    ang = -lbl_80406F68 * 0.5f;
            } else {
                ang = fn_8018C24C(dx, dz);
            }
            ang = ang + RND(2.0f, 4.0f);
            float s = fn_8018D424(ang);
            float cs = fn_8018D25C(ang);
            float rx = dx * cs + Mulf(dz, s);
            float rz = dx * -s + Mulf(dz, cs);
            float sp = RND(2.0f, 3.0f);
            dir.x = Mulf(rx, sp);
            dir.z = Mulf(rz, sp);
            dir.y = Mulf(dy, sp);
        } else {
            float a = RND(-4.0f, 4.0f);
            float b = RND(1.0f, 5.0f);
            float c2 = RND(-4.0f, 4.0f);
            dir.x = a;
            dir.z = c2;
            dir.y = b;
            if (!OGe(RND(0.0f, 1.0f), 0.5f))
                sg = -1.0f;
            float px = F(F32, p, 0x34);
            pos.x = RND(0.5f, 1.5f) * sg + px;
            if (!OGe(RND(0.0f, 1.0f), 0.5f))
                sg = -1.0f;
            float pz = F(F32, p, 0x3c);
            pos.z = RND(0.5f, 1.5f) * sg + pz;
            pos.y = F(F32, p, 0x38) - 1.0f;
        }
        fn_8009BF00(&pos, &dir, F(U32, p, 0x408), 10.0f, -1);
    } while (--n != 0);
}
