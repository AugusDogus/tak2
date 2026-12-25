#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int ParticleEmitter_Kill(char*);
void SceneMgr__DetachInstance(char*, int);
void RenderInstance__ReleaseRuntimeData(char*);
}
// Destructor: release the effect, detach the model if attached, destroy the member, free when asked.
extern "C" void fn_80081634(char* o, int flags)
{
    if (F(char*, o, 0xc4)) ParticleEmitter_Kill(F(char*, o, 0xc4));
    if (F(unsigned, o, 0xd0) & 4) {
        SceneMgr__DetachInstance(o + 0xd4, 0);
        F(unsigned, o, 0xd0) &= ~4;
    }
    RenderInstance__ReleaseRuntimeData(o + 0xd4);
    if (flags & 1) delete o;
}
