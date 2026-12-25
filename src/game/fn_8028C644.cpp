#include "port/types.h"
struct Arr {
    GP(void) data; S32 count, cap;
    ~Arr() { if (data) delete data; }
    void Free()
    {
        if (data) delete data;
        count = 0;
        cap = 0;
        data = 0;
    }
};
struct Mgr {
    char pad[0xc]; GP(void) c; char pad10[0x420]; GP(void) c430; char pad434[0x18]; GP(void) c44c;
    char pad450[0x18]; GP(void) c468; char pad46c[0x14]; GP(void) slot[20]; char pad4d0[0x70];
    GP(Arr) arr[5]; S32 size[5]; char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr gParticleSystem;
void fn_8028CBB4(void*);
int MemFree(void*);
void* memset(void*, int, unsigned int);
}
extern "C" void fn_8028C644(void)
{
    if (!gParticleSystem.c) return;
    for (int i = 0; i < 20; i++)
        if (gParticleSystem.slot[i]) fn_8028CBB4(gParticleSystem.slot[i]);
    MemFree(gParticleSystem.c);
    MemFree(gParticleSystem.c430);
    MemFree(gParticleSystem.c44c);
    MemFree(gParticleSystem.c468);
    gParticleSystem.arr[0]->Free();
    gParticleSystem.arr[1]->Free();
    gParticleSystem.arr[2]->Free();
    gParticleSystem.arr[3]->Free();
    gParticleSystem.arr[4]->Free();
    gParticleSystem.size[0] = 0;
    gParticleSystem.size[1] = 0;
    gParticleSystem.size[2] = 0;
    gParticleSystem.size[3] = 0;
    gParticleSystem.size[4] = 0;
    delete gParticleSystem.arr[0];
    delete gParticleSystem.arr[1];
    delete gParticleSystem.arr[2];
    delete gParticleSystem.arr[3];
    delete gParticleSystem.arr[4];
    memset(&gParticleSystem, 0, sizeof(Mgr));
}
