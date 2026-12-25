// The constructor of CProtagonist; the rest of the class is in protagonist.cpp.
#include "game/functions.h"
#include "game/actor.h"

CProtagonist::CProtagonist(const TypeId& id) : CActor(id)
{
    ObbShape* obb = &box;
    chainLayers.Clear();
    OrientedBox__Construct(obb, &rot, (int)&pos, 0);
    nonProtagonist = 0;
    groupNode = 0;
    RectXZ* r = &reach;
    reach.minX = 0.0f;
    r->minZ = 0.0f;
    r->maxX = 0.0f;
    r->maxZ = 0.0f;
    shape = obb;
    volumes = 0;
    volumeBones = 0;
    volumeCenters = 0;
    useVolumes = 0;
    pushHint = 0;
    stepping = 0;
}
