// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0xc1200000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0xc1200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0xc1200000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41300000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41300000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41300000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41300000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41300000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0xc1200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0xc1200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=0,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xc1200000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=1 PPC_AFTER=fn_8014F9D4:a2+0=0x40000000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41300000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0xc1200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0=0x92100000,0x92100378=0x41200000,0x921003a8=0xc0000000 PPC_RET=fn_8014F9D4=1,fn_80150430=0 PPC_AFTER=fn_8014F9D4:a2+0=0x41100000;fn_801334E0:a2+0=0xbf800000;fn_801334E0:a4+0=0xc1200000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
void fn_801333F8(char*, Vec3f*, Vec3f*, float, float);  // in a2=3 a3=3 out a2=3   (horizontal part of a move step)
void fn_801334E0(char*, F32* dy, F32* vy, F32* g, float t);   // in a3=1 out a2=1 a3=1 a4=1   (vertical part: fall for t)
int fn_8014F9D4(Vec3f* p, F32* outY, S32* outId, Vec3f* col, float y1, float y2);   // in a1=3 out a2=1 a3=1   (ground height)
int fn_80150430(char*, Vec3f* vel, Vec3f* out, Vec3f* body, int mode, float dt);    // in a2=3 a4=3 out a3=3   (slide move)
float fn_8018CF54(float);                // sqrt
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline float Fabs(float x)
{
    union { F32 f; U32 u; } v;
    v.f = x;
    v.u &= 0x7fffffff;
    return v.f;
}
// Air move step of a player component (s; *s = player): the vertical part (fn_801334E0) gives the drop and the new
// vertical speed; when the ground (probed below player+0x374) is higher than the new height, the player first falls
// exactly to it (time from the quadratic of the start speed player+0x3a8 and gravity), moves horizontally for that
// time, and slides along the ground for the rest (fn_80150430); otherwise the plain horizontal step is used.
extern "C" void fn_80133154(char* s, Vec3f* out, float dt, float k)
{
    PORT_TEMP0(F32, dy);
    PORT_TEMP0(F32, vy);
    PORT_TEMP0(F32, g);
    PORT_TEMP0(F32, ground);
    PORT_TEMP0(S32, id);
    vy = F(F32, F(GP(char), s, 0), 0x68);
    fn_801334E0(s, &dy, &vy, &g, dt);
    out->y = dy;
    F(F32, F(GP(char), s, 0), 0x68) = vy;
    if (fn_8014F9D4((Vec3f*)(F(GP(char), s, 0) + 0x374), &ground, &id, 0, -200000.0f, 200000.0f) != 0) {
        char* pl = F(GP(char), s, 0);
        if (!OLe(ground, F(F32, pl, 0x378) + out->y)) {
            PORT_TEMP(Vec3f, off)(0.0f, 0.0f, 0.0f);
            PORT_TEMP(Vec3f, vel)(F(F32, pl, 0x3a4), F(F32, pl, 0x3a8), F(F32, pl, 0x3ac));
            PORT_TEMP0(Vec3f, res);
            float rem = dt;
            if (!OLe(F(F32, pl, 0x378), ground)) {
                float v0 = F(F32, pl, 0x3a8);
                float h = F(F32, pl, 0x378) - ground;
                volatile float gh = (g + g) * h;
                float num = -v0 - fn_8018CF54(v0 * v0 - gh);
                float t;
                if (Tiny(g, num)) {
                    char* q = F(GP(char), s, 0);
                    t = (F(F32, q, 0x378) - ground) / F(F32, q, 0x3a8);
                } else {
                    t = num / g;
                }
                dy = off.y;
                vy = vel.y;
                fn_801334E0(s, &dy, &vy, &g, t);
                off.y = dy;
                vel.y = vy;
                fn_801333F8(s, &off, &vel, t, k);
                rem = dt - t;
            }
            char* q = F(GP(char), s, 0);
            if (fn_80150430(q + 0x4ad0, &vel, &res, (Vec3f*)(q + 0x64), 0, rem) != 0) {
                float x = off.x + res.x, y = off.y + res.y, z = off.z + res.z;
                out->z = z;
                out->x = x;
                out->y = y;
                return;
            }
        }
    }
    fn_801333F8(s, out, (Vec3f*)(F(GP(char), s, 0) + 0x64), dt, k);
}
