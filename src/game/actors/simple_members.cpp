// Saving of CSimple, and the small members of CSimple, PathFollower, CFloater, CRope and the query with a list of boxes.
#include "game/functions.h"
#include "game/actor.h"
#include "game/chain.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/rope.h"
#include "game/script.h"
#include "game/simple.h"

enum { kSimpleRecordMagic = 0x12345678 };

// What CSimple::SaveRestore saves. Other actors are kept by their saveKey, 0 for none.
struct SimpleRecord {
    S32 magic;                      // kSimpleRecordMagic, not checked
    Vec3f obbCenter;                // 0x04
    Vec3f obbCenterLocal;
    Vec3f obbCenterUnscaled;
    Vec3f angles;
    Vec3f targetAngles;
    Vec3f rotateDelay;
    Vec3f scale;
    Vec3f sourceScale;
    Vec3f targetScale;
    Vec3f scaleRate;
    Vec3f scaleDelay;
    Vec3f modelOffset;
    Vec3f targetPos;
    Vec3f carrierDelta;
    F32 targetAlpha;                // 0xAC
    F32 alphaRate;
    F32 targetYVel;
    F32 targetPeakHeight;
    S32 unk_BC;                     // never written
    S32 eventLabel;
    S32 surfaceType;
    S32 carrierKey;                 // 0xC8
    U8 carrierBone;                 // this and the next one are only written if there is a carrier
    F32 carrierBoneBlend;           // 0xD0
    S32 collisionParticipating;
    S32 ignoredActorKey;            // 0xD8
    U32 rotatingToX : 1;            // 0xDC
    U32 rotatingToY : 1;
    U32 rotatingToZ : 1;
    U32 rotateDelayed : 1;
    U32 turned : 1;
    U32 scaled : 1;
    U32 flat : 1;
    U32 scaling : 1;
    U32 scaleDelayed : 1;
    U32 shifted : 1;
    U32 shiftIsLocal : 1;
    U32 unused : 1;
    U32 envActiveLocked : 1;
    U32 envActive : 1;
    U32 hasTarget : 1;
    U32 touched : 1;
    U32 hasAttributes : 1;
    U32 skipScatterUpdate : 1;
    U32 phase1Enabled : 1;
    U32 phase2Enabled : 1;
    U32 phase3Enabled : 1;
    U32 onActiveList : 1;           // saved, but not restored
    U32 alwaysOnStage : 1;
};
SIZE_CHECK(SimpleRecord, 0xE0);
OFFSET_CHECK(SimpleRecord, targetAlpha, 0xAC);
OFFSET_CHECK(SimpleRecord, carrierKey, 0xC8);
OFFSET_CHECK(SimpleRecord, ignoredActorKey, 0xD8);

extern "C" {
}

// The linker dropped the functions here, only their constants are left. The bodies are guesses.
extern "C" float CSimple__Dropped12(int frames)
{
    float n = (float)frames;
    float rate = 1.0f / n;
    if (rate < 0.0f) rate = 0.0f;
    return rate;
}

extern "C" float CSimple__Dropped13(int seconds)
{
    float n = (float)seconds;
    float rate = 1.0f / n;
    if (rate < 0.0f) rate = 0.0f;
    return rate;
}

// Size of the part of the save record that belongs to CSimple.
extern "C" int CSimple__RecordSize(CSimple*) { return sizeof(SimpleRecord); }

int CSimple::GetSaveSize() { return CSimple__RecordSize(this) + CProtagonist::GetSaveSize(); }

int CSimple::SaveRestore(void* record, int save)
{
    SimpleRecord* rec = (SimpleRecord*)record;
    if (save) {
        rec->magic = kSimpleRecordMagic;
        rec->obbCenter = obbCenter;
        rec->obbCenterLocal = obbCenterLocal;
        rec->obbCenterUnscaled = obbCenterUnscaled;
        rec->angles = angles;
        rec->targetAngles = targetAngles;
        rec->rotateDelay = rotateDelay;
        rec->scale = scale;
        rec->sourceScale = sourceScale;
        rec->targetScale = targetScale;
        rec->scaleRate = scaleRate;
        rec->scaleDelay = scaleDelay;
        rec->modelOffset = modelOffset;
        rec->targetPos = targetPos;
        rec->carrierDelta = carrierDelta;
        rec->targetAlpha = targetAlpha;
        rec->alphaRate = alphaRate;
        rec->targetYVel = targetYVel;
        rec->targetPeakHeight = targetPeakHeight;
        rec->eventLabel = eventLabel;
        rec->surfaceType = surfaceType;
        rec->carrierKey = 0;
        if (carrier) {
            rec->carrierKey = carrier->saveKey;
            rec->carrierBone = carrierBone;
            rec->carrierBoneBlend = carrierBoneBlend;
        }
        rec->rotatingToX = rotatingToX;
        rec->rotatingToY = rotatingToY;
        rec->rotatingToZ = rotatingToZ;
        rec->rotateDelayed = rotateDelayed;
        rec->turned = turned;
        rec->scaled = scaled;
        rec->flat = flat;
        rec->scaling = scaling;
        rec->scaleDelayed = scaleDelayed;
        rec->shifted = shifted;
        rec->shiftIsLocal = shiftIsLocal;
        rec->envActiveLocked = envActiveLocked;
        rec->envActive = envActive;
        rec->hasTarget = hasTarget;
        rec->touched = touched;
        rec->hasAttributes = hasAttributes;
        rec->skipScatterUpdate = skipScatterUpdate;
        rec->phase1Enabled = phaseEnabled[0];
        rec->phase2Enabled = phaseEnabled[1];
        rec->phase3Enabled = phaseEnabled[2];
        rec->onActiveList = onActiveList;
        rec->alwaysOnStage = alwaysOnStage;
        rec->collisionParticipating = collisionParticipating;
        rec->ignoredActorKey = 0;
        if (ignoredActor) rec->ignoredActorKey = ignoredActor->saveKey;
    } else {
        obbCenter = rec->obbCenter;
        obbCenterLocal = rec->obbCenterLocal;
        obbCenterUnscaled = rec->obbCenterUnscaled;
        angles = rec->angles;
        targetAngles = rec->targetAngles;
        rotateDelay = rec->rotateDelay;
        scale = rec->scale;
        sourceScale = rec->sourceScale;
        targetScale = rec->targetScale;
        scaleRate = rec->scaleRate;
        scaleDelay = rec->scaleDelay;
        modelOffset = rec->modelOffset;
        targetPos = rec->targetPos;
        carrierDelta = rec->carrierDelta;
        targetAlpha = rec->targetAlpha;
        alphaRate = rec->alphaRate;
        targetYVel = rec->targetYVel;
        targetPeakHeight = rec->targetPeakHeight;
        eventLabel = rec->eventLabel;
        surfaceType = rec->surfaceType;
        carrier = 0;
        if (rec->carrierKey) carrier = (CActor*)CActorMgr__FindBySaveKey(rec->carrierKey);
        carrierBone = rec->carrierBone;
        carrierBoneBlend = rec->carrierBoneBlend;
        rotatingToX = rec->rotatingToX;
        rotatingToY = rec->rotatingToY;
        rotatingToZ = rec->rotatingToZ;
        rotateDelayed = rec->rotateDelayed;
        turned = rec->turned;
        scaled = rec->scaled;
        flat = rec->flat;
        scaling = rec->scaling;
        scaleDelayed = rec->scaleDelayed;
        shifted = rec->shifted;
        shiftIsLocal = rec->shiftIsLocal;
        envActiveLocked = rec->envActiveLocked;
        envActive = rec->envActive;
        hasTarget = rec->hasTarget;
        touched = rec->touched;
        hasAttributes = rec->hasAttributes;
        skipScatterUpdate = rec->skipScatterUpdate;
        phaseEnabled[0] = rec->phase1Enabled;
        phaseEnabled[1] = rec->phase2Enabled;
        phaseEnabled[2] = rec->phase3Enabled;
        alwaysOnStage = rec->alwaysOnStage;
        collisionParticipating = rec->collisionParticipating;
        ignoreInterface = 0;
        ignoredActor = 0;
        if (rec->ignoredActorKey) {
            ignoredActor = (CActor*)CActorMgr__FindBySaveKey(rec->ignoredActorKey);
            if (ignoredActor) ignoreInterface = ignoredActor->collision;
        }
        CSimple__UpdateCollisionMask(this);
    }
    CProtagonist::SaveRestore((char*)record + CSimple__RecordSize(this), save);
    return CSimple::GetSaveSize();
}

// The actor is not kept in a saved game (SAVE_GAME_NONE).
extern "C" void CActor__ClearSaveState(CActor* self) { self->saveKey &= SAVE_GAME_NUMBER_MASK; }

inline int CSimple::HasReached(F32 goal, F32 from, F32 now)
{
    int reached = 0;
    if ((goal <= from && goal >= now) || (!(goal < from) && !(goal > now))) reached = 1;
    return reached;
}
