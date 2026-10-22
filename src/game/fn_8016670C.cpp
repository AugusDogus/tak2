#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/vtab.h"
#include "game/segquery.h"
#include "game/rayquery.h"
#include "game/rayquery_b.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
float fn_8018D424(float);    // sinf
float fn_8018D25C(float);    // cosf
void fn_800DAAF4(char*, char*, char*);
void fn_800DA96C(char*);
void fn_80167D8C(char*, int, float, int);
}
struct WorldObj { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void s17(); };
struct Face { char pad[4]; VS2(a) virtual void s2(Vec3f*, float); };
struct V3i { S32 a, b, c; };

// Place the follower at p->0x34 for facing angle `a`: build the Y rotation, then ray-cast down from *pos.
extern "C" void fn_8016670C(char* p, V3i* pos, float a) {
    float ang = a;
    if (a > 1000.0f || a < -1000.0f) ang = 0.0f;
    char* g0 = F(char*, p, 0);
    while (ang < -lbl_80406F68) ang += lbl_80406F6C;
    while (ang > lbl_80406F68) ang -= lbl_80406F6C;
    F(float, g0, 0x36c) = ang;
    char* g = F(char*, p, 0);
    float th = F(float, g, 0x36c);
    F32* m = (F32*)(g + 0x40);
    float sn = fn_8018D424(th);
    float cs = fn_8018D25C(th);
    float zero = 0.0f, one = 1.0f;
    m[0] = cs;
    m[2] = -sn;
    m[1] = zero;
    m[3] = zero;
    m[8] = cs;
    m[6] = sn;
    m[4] = one;
    m[5] = zero;
    m[7] = zero;
    F(V3i, F(char*, p, 0), 0x34) = *pos;
    ((WorldObj*)F(char*, p, 0))->s17();
    char S[0x48];
    F(int, S, 4) = 0;
    RayQuery rq;
    RayQueryInitB(&rq, *(Vec3f*)pos, -1.0f, zero, one);
    SegPoolReset();
    fn_800DAAF4(p + 8, S, (char*)&rq);
    F(Vec3f, F(char*, p, 0), 0x34) = F(Vec3f, S, 8);
    F(float, F(char*, p, 0), 0x38) = F(float, F(char*, p, 0), 0x38) + F(float, F(char*, p, 0x34c), 0x1c);
    Vec3f* v1 = (Vec3f*)(F(char*, p, 0) + 0x64);
    *v1 = Vec3f(0.0f, 0.0f, 0.0f);
    Vec3f* v2 = (Vec3f*)(F(char*, p, 0) + 0x70);
    *v2 = Vec3f(0.0f, 0.0f, 0.0f);
    fn_800DA96C(p + 8);
    F(char*, p, 0x130) = p + 0x134;
    ((Face*)(p + 0x134))->s2((Vec3f*)(F(char*, p, 0) + 0x34), a);
    fn_80167D8C(p, 0, 0.0f, 0x4900);
    fn_80004020((char*)&rq, 2);
}
