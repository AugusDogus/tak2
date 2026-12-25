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
extern "C" void fn_800FE834(FollowCam* p, int mode, float h) {
    if (!(__builtin_fabsf(h) >= 1e-7f)) h = p->defHeight;
    switch (mode) {
    case 0:
        if (p->heightLock) {
            p->heightSaved = 1;
            p->savedHeight = h;
            p->len = fn_8018CF54(h * h + p->dist * p->dist);
            if (!(p->len >= 3.5f)) p->len = 3.5f;
            return;
        }
        break;
    case 1:
        p->heightLock = 1;
        break;
    case 2:
        if (p->heightSaved) {
            h = p->savedHeight;
            p->heightSaved = 0;
        }
        p->heightLock = 0;
        break;
    }
    p->height = h;
    p->len = fn_8018CF54(h * h + p->dist * p->dist);
    if (!(p->len >= 3.5f)) p->len = 3.5f;
}
