// The constructor of CProtagonist; the rest of the class is in protagonist.cpp.
#define OWNS_80249FE8
#include "game/functions.h"
#include "game/actor.h"

CProtagonist::CProtagonist(const TypeId& id) : CActor(id)
{
    ObbShape* obb = &box;
    chainLayers.Clear();
    OrientedBox__Construct(obb, &rot, (int)&pos, 0);
    nonProtagonist = 0;
    groupNode = 0;
    F32* v = unk_174;       // unk_174[i] for all four gives other code
    unk_174[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    shape = obb;
    volumes = 0;
    volumeBones = 0;
    volumeCenters = 0;
    useVolumes = 0;
    pushHint = 0;
    unk_188 = 0;
}
