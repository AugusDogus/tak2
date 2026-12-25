#include "port/types.h"
struct Arr { GP(void) data; S32 count, cap; };
struct Mgr {
    char pad[0x480]; GP(void) slot[20]; S32 state[20]; char pad520[0x20];
    GP(Arr) arr[5]; S32 size[5]; char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr gParticleSystem;
int fn_8028D2FC(void*);
void fn_8028D47C(void*);
void ParticleMgr__KillLibraryEmitters(void*);
void SwooshStreak__KillLibraryStreaks(void*);
void SwooshStreak__FreeLibraryAssets(void*);
void fn_8028CFCC(int, Arr*);
int fn_80274C38(void*, int);
}
// size[i] = smallest power of two above the element count, 0 for an empty array
#define FIT(i) \
    if (gParticleSystem.arr[i]->count == 0) { \
        gParticleSystem.size[i] = 0; \
    } else { \
        gParticleSystem.size[i] = 1; \
        while (gParticleSystem.size[i] <= gParticleSystem.arr[i]->count) gParticleSystem.size[i] *= 2; \
    }
extern "C" void fn_8028CBB4(void* o)
{
    int id = fn_8028D2FC(o);
    if (id == 20) return;
    fn_8028D47C(o);
    ParticleMgr__KillLibraryEmitters(o);
    SwooshStreak__KillLibraryStreaks(o);
    SwooshStreak__FreeLibraryAssets(o);
    fn_8028CFCC(id, gParticleSystem.arr[0]);
    fn_8028CFCC(id, gParticleSystem.arr[1]);
    fn_8028CFCC(id, gParticleSystem.arr[2]);
    fn_8028CFCC(id, gParticleSystem.arr[3]);
    fn_8028CFCC(id, gParticleSystem.arr[4]);
    FIT(0)
    FIT(1)
    FIT(2)
    FIT(3)
    FIT(4)
    fn_80274C38(o, 0);
    gParticleSystem.slot[id] = 0;
    gParticleSystem.state[id] = 0;
}
