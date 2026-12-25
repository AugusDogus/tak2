// Saving of CSimple, and the small members of CSimple, PathFollower, CFloater, CRope and the query with a list of boxes.
#include "game/functions.h"
#include "game/actor.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"

enum { kSimpleRecordMagic = 0x12345678 };

// What CSimple::Actor_v23 saves. Other actors are kept by their saveKey, 0 for none.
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
extern char gAttrReader[];          // reader of the level settings
}

// Size of the part of the save record that belongs to CSimple.
extern "C" int CSimple__RecordSize(CSimple*) { return sizeof(SimpleRecord); }

int CSimple::Actor_v22() { return CSimple__RecordSize(this) + CProtagonist::Actor_v22(); }

int CSimple::Actor_v23(void* record, int save)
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
            if (ignoredActor) ignoreInterface = (ActorInterface*)ignoredActor->collision;
        }
        CSimple__UpdateCollisionMask(this);
    }
    CProtagonist::Actor_v23((char*)record + CSimple__RecordSize(this), save);
    return CSimple::Actor_v22();
}

// The actor is not kept in a saved game (SAVE_GAME_NONE).
extern "C" void CActor__ClearSaveState(CActor* self) { self->saveKey &= SAVE_GAME_NUMBER_MASK; }

// Compiler-made: constructs the globals of the original file, which is only gAttrReader.
extern "C" void fn_8020BE48(int construct, int priority)
{
    if (priority == 0xFFFF && construct) PropertyStream__ctor(gAttrReader);
}

void CSimple::Simple_v48(CActor* who, F32) { ProtagonistOn(who); }

int CSimple::Simple_v51() { return 0; }

// Moves the box with the actor, also if obbInWorldLocked is set.
void CSimple::Actor_v17() { obbCenter = obbCenterLocal * rot + pos; }

void CSimple::Actor_v20() { CProtagonist::Actor_v20(); }

CActor* CSimple::ActorInterface_v05() { return this; }

void* CSimple::ActorInterface_v14() { return &box; }

CollisionVolumeSet* CSimple::ActorInterface_v16() { return Protagonist_v36(); }

// The volumes need StageEntity_v01, a single box does not.
void CSimple::Protagonist_v37(int use)
{
    useVolumes = use;
    if (use) selectShape = 1;
    else selectShape = 0;
}

ActorInterface* CSimple::ActorInterface_v18() { return ignoreInterface; }

void CSimple::Simple_v52() {}

void CSimple::Simple_v53() {}

int CSimple::Simple_v54() { return 1; }

extern "C" int CSimple__HasTarget(CSimple* self) { return self->hasTarget; }

extern "C" void CSimple__SetFadeOutBeforeRemoval(CSimple* self, int fade) { self->fadeOutBeforeRemoval = fade; }

Vec3f CSimple::ActorInterface_v06(const Vec3f& point) { return ObbShape::Rows(point - pos, rot); }

Vec3f CSimple::ActorInterface_v07(const Vec3f& point) { return pos + point * rot; }

Vec3f CSimple::ActorInterface_v09(const Vec3f& dir) { return ObbShape::Rows(dir, rot); }

Vec3f CSimple::ActorInterface_v10(const Vec3f& dir) { return dir * rot; }

// angVel is in the frame of the actor.
Vec3f CSimple::ActorInterface_v08(const Vec3f& point) { return vel + Cross(pos - point, angVel * rot); }

int CSimple::ActorInterface_v11(const Vec3f&, const Vec3f&, int) { return surfaceType; }

void PathFollower::PathFollower_v14(Vec3f* point) { distance = path->GetNearestDistance(*point); }

void PathFollower::PathFollower_v15(F32 speed) { targetSpeed = speed; }

void PathFollower::PathFollower_v16(F32 speed) { this->speed = speed; }

// Debug display of the path, which has to be a BezierPath.
void PathFollower::PathFollower_v22() { ((BezierPath*)path)->DebugDrawCurve(0.25f); }

int CFloater::Simple_v54() { return stationary; }

extern "C" int CMover__GetIgnoreGroundCol(CMover* self) { return self->ignoreGroundCol; }

// The destructor of RopeChain.
extern "C" void RopeChain__dtor(RopeChain* self, int flags) { DynamicBoneChain__Destroy(self, flags); }

int CRope::Simple_v55() { return 7; }

// The actor that a script instance belongs to.
extern "C" CActor* ts_GetActor(ts_Actor* ts) { return ts->actorInfo.actor; }

static inline void SetBoxAround(StageVolume* out, const Vec3f& center, const Vec3f& half)
{
    out->lo = center - half;
    out->hi = center + half;
}

// The volumes of the query, a member behind CQuery that the class does not declare.
#define VOLUMES(query) OFF(CollisionVolumeSet*, query, 0x5C)

// CQueryObbChildList::StageEntity_v00: the bounding box of the volumes, along the axes of the world.
extern "C" int CQueryObbChildList__GetBounds(CQueryObbChildList* self, StageVolume* out)
{
    CollisionVolumeSet* volumes = VOLUMES(self);
    out->kind = 2;
    ObbShape* b = volumes->bounds;
    Vec3f e;
    e.x = X(b->Half()) * Abs(b->rot->m[0]) + Y(b->Half()) * Abs(b->rot->m[3]) + Z(b->Half()) * Abs(b->rot->m[6]);
    e.y = X(b->Half()) * Abs(b->rot->m[1]) + Y(b->Half()) * Abs(b->rot->m[4]) + Z(b->Half()) * Abs(b->rot->m[7]);
    e.z = X(b->Half()) * Abs(b->rot->m[2]) + Y(b->Half()) * Abs(b->rot->m[5]) + Z(b->Half()) * Abs(b->rot->m[8]);
    SetBoxAround(out, b->Pos(), e);
    return 1;
}

static inline int Contains(IgnoreList* list, CActor* actor)
{
    if (list && actor) {
        int n = list->count;
        for (int i = 0; i < n; i++) {
            if (actor == list->data[i]) return 1;
        }
    }
    return 0;
}

CollisionInterface* CQueryObbChildList::StageEntity_v01(CStageEntity* other)
{
    int skip = Contains(ignored, (CActor*)other);
    if (skip) return 0;
    return VOLUMES(this);
}

const char* CQueryObbChildList::GetTypeName() { return "ObbChildList"; }

// Whether a value that moves from `from` to `now` has reached or passed `goal`, in either direction.
extern "C" int HasReachedValue(float goal, float from, float now)
{
    int reached = 0;
    if ((goal <= from && goal >= now) || (!(goal < from) && !(goal > now))) reached = 1;
    return reached;
}

// Compiler-made: entries of the lists of static constructors and destructors.
extern "C" void fn_8020C67C() { fn_8020BE48(1, 0xFFFF); }

extern "C" void fn_8020C6A8() { fn_8020BE48(0, 0xFFFF); }
