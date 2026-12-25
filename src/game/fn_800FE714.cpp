#include "port/types.h"
extern "C" float fn_8018CF54(float);
struct FollowCam {
    char p0[0xf8];
    F32 fF8, dist, f100, height, savedHeight;
    S32 heightSaved, heightLock;
    char p114[0x120 - 0x114];
    F32 savedDist;
    S32 distSaved, distLock;
    F32 f12c, f130;
    char p134[4];
    S32 f138;
    char p13c[0x160 - 0x13c];
    F32 defDist, defHeight;
    char p168[0x25c - 0x168];
    F32 len;
};
extern "C" void fn_800FE714(FollowCam* p, int mode, float d, float time) {
    if (!(__builtin_fabsf(d) >= 1e-7f)) d = p->defDist;
    switch (mode) {
    case 0:
        if (p->distLock) {
            p->distSaved = 1;
            p->savedDist = d;
            p->len = fn_8018CF54(d * d + p->height * p->height);
            if (!(p->len >= 3.5f)) p->len = 3.5f;
            return;
        }
        break;
    case 1:
        p->distLock = 1;
        break;
    case 2:
        if (p->distSaved) {
            d = p->savedDist;
            p->distSaved = 0;
        }
        p->distLock = 0;
        break;
    }
    p->f12c = time;
    p->f130 = p->dist;
    p->f138 = 1;
    p->fF8 = d + 0.7f;
    p->dist = d;
    p->f100 = d + -0.3f;
    p->len = fn_8018CF54(d * d + p->height * p->height);
    if (!(p->len >= 3.5f)) p->len = 3.5f;
}
