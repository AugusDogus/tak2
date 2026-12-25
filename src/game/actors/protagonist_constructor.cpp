// The constructor of CProtagonist; the rest of the class is in protagonist.cpp.
#include "game/functions.h"
#include "game/actor.h"

// Clears the area that the actor reaches. Retail's linker dropped the function; its code is a guess.
extern "C" void CProtagonist__Dropped1(CProtagonist* self) { self->reach.Set(0.0f, 0.0f, 0.0f, 0.0f); }

// Bits of CProtagonist::pushHint. Nothing uses the last three.
const S32 kHintImpotent = 1;
const S32 kHintJuggernaut = 2;
const S32 kHint4 = 4;
extern const S32 kHint8 = 8;
extern const S32 kHint10 = 0x10;
extern const S32 kHint20 = 0x20;

// Result bits of ResolveContactForBoth and ResolveContact.
const S32 kContactIgnored = 0;
const S32 kContactMoved = 1;
const S32 kContactEndStep = 2;
const S32 kContactTooLate = 4;
const S32 kContactMovedEndStep = 3;
const S32 kContactEndStep2 = 2;

CProtagonist::CProtagonist(const TypeId& id) : CActor(id)
{
    ObbShape* obb = &box;
    chainLayers.Clear();
    OrientedBox__Construct(obb, &rot, &pos, 0);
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
