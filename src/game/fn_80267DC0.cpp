#include "port/types.h"
// ppcdiff-plain: off the original reads an uninitialised stack Vec3f for g->0x6c outside 0..2 (undefined behaviour); only the defined modes are compared
// ppcdiff-run: PPC_RET=fn_8026837C=0x91100000 PPC_POKE=0x9110006c=0
// ppcdiff-run: PPC_RET=fn_8026837C=0x91100000 PPC_POKE=0x9110006c=1
// ppcdiff-run: PPC_RET=fn_8026837C=0x91100000 PPC_POKE=0x9110006c=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" float fabsf(float);
extern "C" {
char* fn_8026837C(char* o);              // frame context of o
float fn_80267CA8(char* o);
float fn_80267C38(char* o);
int fn_8026B1E8(char* h, Vec3f* pos, float c, float b, float a, F32* r1, F32* r2);
void fn_8026B0D8(char* p, Vec3f* pos, char* hit, F32* a, F32* b);
int fn_8026849C(char* o);
float fn_8026AF38(Vec3f* a, Vec3f* b, char* c, char* d, float cnt, float f);
float fn_8030BD0C(float);                // acosf
}

// Object in the context g (+0x20 hit object with slot 23, +0x40 parameters): vptr at +0x60.
struct Hit {
    char pad[0x60];
    VS8(a) VS8(b) VS7(c) virtual char* Query(Vec3f* p);
};

// Step an object o: refresh its cached vectors (+0x58, +0x64) from their sources, move them into the
// frame of its context (mode g->0x6c: 0 none, 1 matrix at g->0x94 + offset g->0xa4, 2 matrix at
// g+0x70 + offset g+0x98), query the surface at the new position (+0x78) and return whether it
// was hit; also stores the contact angle (+0xa4) and a retry time (+0xb0).
extern "C" int fn_80267DC0(char* o, unsigned n) {
    if (F(Vec3f*, o, 0x70)) F(Vec3f, o, 0x58) = *F(Vec3f*, o, 0x70);
    Vec3f* u = (Vec3f*)(o + 0x64);
    if (F(Vec3f*, o, 0x74)) *u = *F(Vec3f*, o, 0x74);
    char* g = fn_8026837C(o);
    Vec3f* w = (Vec3f*)(o + 0x58);
    Vec3f pos;
    int mode = F(int, g, 0x6c);
    switch (mode) {
    case 1: {
        Vec3f t = *w * *F(Mtx33*, g, 0x94);
        pos = t + *F(Vec3f*, g, 0xa4);
        break;
    }
    case 2: {
        Vec3f t = *w * *(Mtx33*)(g + 0x70);
        pos = t + F(Vec3f, g, 0x98);
        break;
    }
    case 0:
    default:
        pos = *w;
        break;
    }
    F(Vec3f, o, 0x78) = pos;
    Vec3f v;
    switch (mode) {
    case 0:
        v = *u;
        break;
    case 1:
    case 2: {
        F32* M = mode == 1 ? F(F32*, g, 0x94) : (F32*)(g + 0x70);
        v = Vec3f(u->z * M[2] + (u->x * M[0] + u->y * M[1]),
                  u->z * M[5] + (u->x * M[3] + u->y * M[4]),
                  u->z * M[8] + (u->x * M[6] + u->y * M[7]));
        break;
    }
    }
    if (F(Vec3f*, g, 0xa8)) v = v + *F(Vec3f*, g, 0xa8);
    F(Vec3f, o, 0x84) = v;
    char* hit = F(Hit*, g, 0x20)->Query((Vec3f*)(o + 0x78));
    float spd = F(float, o, 0x98);
    float fa = spd;
    if (!(fabsf(spd) >= 1.0e-7f)) fa = F(float, g, 0x48);
    float fb = fa * fn_80267CA8(o);
    float fc = F(float, g, 0x4c) * (1.0f - fn_80267C38(o));
    int ok = fn_8026B1E8(*(GP(char)*)hit, (Vec3f*)(o + 0x78), fc, fb, fa, (F32*)(o + 0xa0), (F32*)(o + 0x9c));
    char* wp = F(char*, g, 0x60);
    if (ok && wp) {
        if (n == 0 || n > F(unsigned, o, 0xb0)) {
            fn_8026B0D8(wp, (Vec3f*)(o + 0x78), hit + 4, (F32*)(o + 0xa8), (F32*)(o + 0xac));
            int k = fn_8026849C(o) ? F(int, g, 0x64) : F(int, g, 0x68);
            if (k) F(unsigned, o, 0xb0) = n + k;
        }
        ok = fabsf(F(float, o, 0xa8)) >= 1.0e-7f;
    }
    if (F(int, g, 0x54) && F(char*, o, 8) && ok) {
        float cnt = (float)F(unsigned, F(char*, F(char*, o, 8), 0x14), 8);
        float t = fn_8026AF38((Vec3f*)(o + 0x78), (Vec3f*)(o + 0x84), hit + 4, hit + 0x14, cnt, F(float, g, 0x58));
        F(float, o, 0xa4) = fn_8030BD0C(t / cnt) * 39.863136f;
    } else {
        F(float, o, 0xa4) = 0.0f;
    }
    return ok;
}
