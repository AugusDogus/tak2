// Constructor of GroundDecalSet, the decals of one kind.
#define OWNS_802E4EA4
#include "game/functions.h"
#include "game/effect.h"

inline void* operator new(unsigned, void* p) { return p; }

extern "C" GroundDecalSet* GroundDecalSet__Construct(GroundDecalSet* self, GroundDecalMgr* mgr)
{
    new (&self->decals) PoolList<GroundDecal>(16, 32);
    self->mgr = mgr;
    self->fadeTime = 3.0f;
    self->holdTime = 6.0f;
    self->alpha = 1.0f;
    self->model = 0;
    self->scaleZ = 1.0f;
    self->scaleX = 1.0f;
    self->rayHeight = 1.0f;
    self->groundOffset = 0.001f;
    self->angleVar = 0.0f;
    self->maxDecals = 200;
    self->count = 0;
    return self;
}
