// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    U32 handle;
    U32 flags;
    char pad[0x110 - 8];
} Emitter;
extern GP(Emitter) gParticleEmitters[];
int fn_8029370C(unsigned int handle);
}
extern "C" int Emitter__Deactivate(unsigned int handle)
{
    Emitter* e = &gParticleEmitters[0][handle >> 16];
    unsigned int id = e->handle;
    if (id != handle) return 0;
    if (fn_8029370C(id) != 0) return 0;
    e->flags &= ~0x40;
    return 1;
}
