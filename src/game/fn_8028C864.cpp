#include "port/types.h"
struct Arr { GP(void) data; S32 count, cap; };
struct Mgr {
    char pad[0x2a0]; S32 t66[20]; S32 t65[20]; S32 t64[20]; S32 t6a[20]; S32 t6c[20];
    char pad430[0x480 - 0x430]; S32 slot[20]; S32 state[20]; char pad520[0x20];
    GP(Arr) arr[5]; S32 size[5]; char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr gParticleSystem;
int dblLoad(int, int, int);
int dblFindSection(int, const char*, int, int);
void fn_8028CDF8(int, int, int, Arr*);
}
// size[i] = smallest power of two above the element count, 0 for an empty array
#define FIT(i) \
    if (gParticleSystem.arr[i]->count == 0) { \
        gParticleSystem.size[i] = 0; \
    } else { \
        gParticleSystem.size[i] = 1; \
        while (gParticleSystem.size[i] <= gParticleSystem.arr[i]->count) gParticleSystem.size[i] *= 2; \
    }
extern "C" int fn_8028C864(int id)
{
    int k;
    for (k = 0; k < 20; k++)
        if (gParticleSystem.slot[k] == 0) break;
    if (k == 20) return 0;
    int h = dblLoad(id, 0, 0);
    if (!h) return 0;
    for (int j = 0; j < 20; j++)
        if (gParticleSystem.slot[j] == h) return h;
    gParticleSystem.slot[k] = h;
    gParticleSystem.state[k] = dblFindSection(0x82, "1000", h, 0);
    gParticleSystem.t66[k] = dblFindSection(0x66, "1000", h, 0);
    gParticleSystem.t64[k] = dblFindSection(0x64, "1000", h, 0);
    gParticleSystem.t65[k] = dblFindSection(0x65, "1000", h, 0);
    gParticleSystem.t6a[k] = dblFindSection(0x6a, "1000", h, 0);
    gParticleSystem.t6c[k] = dblFindSection(0x6c, "1000", h, 0);
    fn_8028CDF8(h, k, 0x88, gParticleSystem.arr[0]);
    fn_8028CDF8(h, k, 0x85, gParticleSystem.arr[1]);
    fn_8028CDF8(h, k, 0x84, gParticleSystem.arr[2]);
    fn_8028CDF8(h, k, 0x8a, gParticleSystem.arr[3]);
    fn_8028CDF8(h, k, 0x8b, gParticleSystem.arr[4]);
    FIT(0)
    FIT(1)
    FIT(2)
    FIT(3)
    FIT(4)
    return h;
}
