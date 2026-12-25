// Constructor of GroundDecalSet, the decals of one kind.
#include "game/functions.h"
#include "game/effect.h"

GroundDecalSet::GroundDecalSet(GroundDecalMgr* mgr) : decals(0), pool(16, 32)
{
    this->mgr = mgr;
    fadeTime = 3.0f;
    holdTime = 6.0f;
    alpha = 1.0f;
    model = 0;
    scaleZ = 1.0f;
    scaleX = 1.0f;
    rayHeight = 1.0f;
    groundOffset = 0.001f;
    angleVar = 0.0f;
    maxDecals = 200;
    count = 0;
}
