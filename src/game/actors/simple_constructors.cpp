// Constructors of CSimple; the rest of the class is in simple_setup.cpp, simple_transform.cpp, simple_update.cpp and simple_members.cpp.
#include "game/functions.h"
#include "game/simple.h"

extern "C" {
extern char lbl_803A8040[0x64];         // path the next model is loaded from instead of the usual one, empty for none
extern const S32 lbl_80407070;          // CProtagonist::pushHint: 2
}

CSimple::CSimple() : CProtagonist(*kClass_Simple)
{
    collisionLayers.Clear();
    hasAttributes = 0;
    readerArg1 = 0;
    readerArg0 = 0;
    name[0] = 0;
    modelName[0] = 0;
    lbl_803A8040[0] = 0;
    collisionLayers = kLayer1FBFFFFF;
    collisionParticipating = -1;
    frameEvent = -1;
    collision = this;
    rot.SetIdentity();
    scale.Set(1.0f, 1.0f, 1.0f);
    sourceScale.Set(1.0f, 1.0f, 1.0f);
    modelOffset.Set(0.0f, 0.0f, 0.0f);
    obbCenterLocal.Set(0.0f, 0.0f, 0.0f);
    pushHint = lbl_80407070;
    selectShape = 0;
    ignoreActor = 0;
    envActive = 1;
    carrier = 0;
    carrierOrientToBone = 0;
    carrierBoneAngles.Set(0.0f, 0.0f, 0.0f);
    phaseEnabled[0] = 1;
    phaseEnabled[1] = 1;
    sourceInstance = 0;
    phaseEnabled[2] = 1;
    visibilitySet = -2;
    alwaysOnStage = 0;
}

CSimple::CSimple(const TypeId& id) : CProtagonist(id)
{
    collisionLayers.Clear();
    hasAttributes = 0;
    readerArg1 = 0;
    readerArg0 = 0;
    name[0] = 0;
    modelName[0] = 0;
    lbl_803A8040[0] = 0;
    collisionLayers = kLayer1FBFFFFF;
    collisionParticipating = -1;
    frameEvent = -1;
    collision = this;
    rot.SetIdentity();
    scale.Set(1.0f, 1.0f, 1.0f);
    sourceScale.Set(1.0f, 1.0f, 1.0f);
    modelOffset.Set(0.0f, 0.0f, 0.0f);
    obbCenterLocal.Set(0.0f, 0.0f, 0.0f);
    pushHint = lbl_80407070;
    selectShape = 0;
    ignoreActor = 0;
    envActive = 1;
    carrier = 0;
    carrierOrientToBone = 0;
    carrierBoneAngles.Set(0.0f, 0.0f, 0.0f);
    phaseEnabled[0] = 1;
    phaseEnabled[1] = 1;
    sourceInstance = 0;
    phaseEnabled[2] = 1;
    visibilitySet = -2;
    alwaysOnStage = 0;
}
