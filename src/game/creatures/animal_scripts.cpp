// Script natives of the animals: targets, head control and running away for all of them, then the bear, the boar and the gators.
#define OWNS_80006CC4
#include "game/functions.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/chain.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"
#include "game/water.h"
#include "game/world.h"

// What Animal__CheckCollision gets when the obstacle is not an actor (descriptive names).
struct ObstacleAngles {
    F32 unk_0;
    F32 angle;                  // 0x04, radians
};
struct ObstacleInfo {
    S32 unk_0;
    GP(ObstacleAngles) angles;  // 0x04
};

// Nearest hit of a segment with a water surface.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    WaterMesh* mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

// Room for a copy of the trampoline state of the avatar, whose copy constructor is AvatarRoamTrampoline__CopyConstruct.
struct TrampolineStateCopy {
    char unk_0[0x12C];
    S32 bounce;                 // 0x12C, by the speed of the fall: 0 slow, 1, 2 fast
};
SIZE_CHECK(TrampolineStateCopy, sizeof(AvatarRoamTrampoline));

// ts_Actor::scriptFlags, as the scripts of the animals use them.
enum {
    kGatorHasBitten = 0x40,     // in this leap
    kGatorSplashed = 0x80,      // changes when it falls into the water
    kGatorOverLand = 0x100,     // no water where the leap ends
    kBoarBreaksThings = 0x800,  // exploders are targets too
    kHeadControl = 0x800000
};

extern "C" {
extern S32 lbl_803909A8[20];            // actor types that bees attack
extern S32 lbl_803909F8[10];            // that an acorn storm hits
extern S32 lbl_80390A20[7];             // that follow a stink
extern S32 lbl_80390A3C[6];             // that a boar rams, the last one is ACTOR_EXPLODER
extern S32 lbl_80405F88;                // random seed
extern U32 lbl_80405708;                // event groups that hear of the removal of an ignored actor
extern U32 lbl_80407070;                // CProtagonist::pushHint: 2, cannot be pushed
extern Vec3f lbl_803D613C;              // zero

// Bones and script variables of the head control, by type. The bone numbers are 0xFF until they are looked up.
extern U8 frogHead asm("lbl_80404D40"), frogSpine asm("lbl_80404D41");
extern S32 frogTarget asm("lbl_80404D44"), frogFrames asm("lbl_80404D48");
extern Mtx44 frogRest asm("lbl_803BEC54");
extern U8 skunkHead asm("lbl_80404D4C"), skunkSpine asm("lbl_80404D4D");
extern S32 skunkTarget asm("lbl_80404D50"), skunkFrames asm("lbl_80404D54"), skunkLastYaw asm("lbl_80404D58");
extern Mtx44 skunkRest asm("lbl_803BEC94");
extern U8 boarHead asm("lbl_80404D5C"), boarSpine asm("lbl_80404D5D");
extern S32 boarTarget asm("lbl_80404D60"), boarFrames asm("lbl_80404D64"), boarLastYaw asm("lbl_80404D68");
extern Mtx44 boarRest asm("lbl_803BECD4");
extern U8 bearHead asm("lbl_80404D6C"), bearSpine asm("lbl_80404D6D");
extern S32 bearTarget asm("lbl_80404D70"), bearFrames asm("lbl_80404D74"), bearLastYaw asm("lbl_80404D78");
extern Mtx44 bearRest asm("lbl_803BED14");
extern U8 beaverHead asm("lbl_80404D7C"), beaverSpine asm("lbl_80404D7D");
extern S32 beaverTarget asm("lbl_80404D80"), beaverFrames asm("lbl_80404D84"), beaverLastYaw asm("lbl_80404D88");
extern Mtx44 beaverRest asm("lbl_803BED54");
extern U8 gatorHead asm("lbl_80404D8C"), gatorNeck asm("lbl_80404D8D");
extern S32 gatorTarget asm("lbl_80404D90"), gatorFrames asm("lbl_80404D94");
extern Mtx44 gatorRest asm("lbl_803BED94");
// Hands of the bear.
extern U8 bearRightHand asm("lbl_80404D98"), bearLeftHand asm("lbl_80404D99");
// Static local of DeathGator__IsWaterValid.
extern Vec3f waterProbe asm("lbl_803BEC18");
extern S32 waterProbeIsSet asm("lbl_80405B50");

int FindActorType(const char* name) asm("ActorTypeIdFromName");
void SendEvent(CEventDispatcher* events, int id, void* data, CActor* sender, EventHandler* to) asm("CEventDispatcher__Send");
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
int SplashMgr_CastSegment(CSplashMgr* pools, const Segment* segment, void* hit, Vec3f* flow) asm("Water__CastSegmentPools");
void CopyTrampolineState(TrampolineStateCopy* to, const AvatarRoamTrampoline* from) asm("AvatarRoamTrampoline__CopyConstruct");

void Animal__UpdateHeadControl(CSimple* self);
}

// Angle of a direction to the ground, negative for up.
static inline float Pitch(const Vec3f& v)
{
    float y = v.y;
    return -Atan2(y, LenXZ(v));
}
// The product a * b, built in the result: Mtx33::operator* and Times make one more copy.
static inline Mat33 Product(const Mtx33& a, const Mtx33& b)
{
    return Mat33(a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6], a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7],
        a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8], a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6],
        a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7], a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8],
        a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6], a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7],
        a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8]);
}
static inline float DistSqXZ(const Vec3f& a, const Vec3f& b)
{
    Vec3f d = a - b;
    return LenSqXZ(d);
}
static inline float AngleXZ(const Vec3f& a, const Vec3f& b) { return Atan2(a.x - b.x, a.z - b.z); }
static inline void PushVec(ts_Actor* ts, int thread, const Vec3f& v)
{
    ts_PushFloat(ts, thread, v.x);
    ts_PushFloat(ts, thread, v.y);
    ts_PushFloat(ts, thread, v.z);
}
static inline CSimple* Self(ts_Actor* ts) { return (CSimple*)(CActor*)ts->actorInfo.actor; }

extern "C" {
// Looks for a target when it is time. Arguments: name of an actor type or of a target list, two switches, time of the next
// search, its period, the present target, an actor to skip, the largest squared distance, the largest difference in height,
// and a squared distance within which the script asks again at once. Pushes the target, the next time and whether there is one.
void Animal__CheckForActor(ts_Actor* ts, int thread)
{
    int found = 0;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int enabled = ts_PopInt(ts, thread);
    int enabled2 = ts_PopInt(ts, thread);
    float nextTime = ts_PopFloat(ts, thread);
    float period = ts_PopFloat(ts, thread);
    int current = ts_PopInt(ts, thread);
    CActor* exclude = (CActor*)ts_PopInt(ts, thread);
    CActor* target = (CActor*)current;
    float maxDistSq = ts_PopFloat(ts, thread);
    float maxHeight = ts_PopFloat(ts, thread);
    float nearDistSq = ts_PopFloat(ts, thread);
    CSimple* self = Self(ts);

    if ((enabled & enabled2) && !(gTime.prevTime < nextTime)) {
        nextTime = gTime.prevTime + period;
        S32* types = 0;
        int count;
        int avatars = 0;
        S32 type = FindActorType(name);
        if (type != ACTOR_NONE) {
            target = (CActor*)CActorMgr__FindNearestOfTypes((int*)&type, 1, self, exclude, 1);
        } else if (strcasecmp(name, "avatar") == 0) {
            avatars = 1;
        } else if (strcmp(name, "beetargets") == 0) {
            types = lbl_803909A8;
            count = 20;
        } else if (strcmp(name, "acornstorm") == 0) {
            types = lbl_803909F8;
            count = 10;
            avatars = 1;
        } else if (strcmp(name, "stinktarget") == 0) {
            types = lbl_80390A20;
            count = 7;
            avatars = 1;
        } else if (strcmp(name, "boartarget") == 0) {
            types = lbl_80390A3C;
            count = 6;
            if (!(self->ts->scriptFlags & kBoarBreaksThings)) count = 5;
        }
        if (types || avatars) {
            if (types) target = (CActor*)CActorMgr__FindNearestOfTypes((int*)types, count, self, exclude, 1);
            if (avatars) {
                FindNearestEvent nearest;
                nearest.found = 0;
                nearest.range = 100000.0f;
                nearest.pos = self->pos;
                SendEvent(&gEvents, EVENT_TO_AVATARS | EVENT_FIND_NEAREST_AVATAR, &nearest, self, 0);
                CAvatar* avatar = (CAvatar*)(CActor*)nearest.found;
                // Bees do not follow into the water or attack a frog, boars leave a boar alone.
                if (avatar == exclude) {
                    nearest.found = 0;
                } else if (self->actorType == ACTOR_BEES) {
                    if (avatar->mode == AVATAR_MODE_SWIM) nearest.found = 0;
                    if (avatar->inventory->guise == AVATAR_ITEM_FROG) nearest.found = 0;
                } else if (self->actorType == ACTOR_BOAR) {
                    if (avatar->inventory->guise == AVATAR_ITEM_BOAR) nearest.found = 0;
                }
                if (nearest.found) {
                    if (!target) {
                        target = nearest.found;
                    } else {
                        Vec3f toAvatar = nearest.found->Pos() - self->Pos();
                        float distSq = LenSq(toAvatar);
                        Vec3f toTarget = target->Pos() - self->Pos();
                        if (distSq < LenSq(toTarget)) target = nearest.found;
                    }
                }
            }
        }
        if (target) {
            Vec3f d = target->Pos() - self->Pos();
            float distSq = LenSq(d);
            if (!(distSq > maxDistSq) && !(__builtin_fabsf(target->Pos().y - self->Pos().y) > maxHeight)) {
                target->deathEvents |= EVENT_TO_ACTORS;
                found = 1;
            }
            if (!found) target = 0;
            if (distSq < nearDistSq) nextTime = 0.0f;
        }
    }
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)target);
    ts_PushFloat(ts, thread, nextTime);
    ts_PushInt(ts, thread, found);
}

// Classifies an obstacle: 3 an avatar, 4 an actor, 5 a mover that can be pushed, 6 an exploder, 0 another actor. Without an
// actor: 1 if the angle of the second argument is above 20 degrees, else 2.
void Animal__CheckCollision(ts_Actor* ts, int thread)
{
    CMover* other = (CMover*)ts_PopInt(ts, thread);
    ObstacleInfo* obstacle = (ObstacleInfo*)ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    int result = 0;
    if (other) {
        if (IsType(other, kClass_Avatar)) {
            result = 3;
        } else if (IsType(other, kClass_Mover)) {
            int isFree = 0;
            if (!other->Simple_v54()) isFree = other->carrier == 0;
            if (isFree && !(other->Protagonist_v29(self) & lbl_80407070)) result = 5;
            else result = 4;
        } else if (IsType(other, kClass_Exploder)) {
            result = 6;
        } else if (IsType(other, kClass_Simple)) {
            result = 4;
        }
    } else {
        result = 2;
        if (obstacle && obstacle->angles->angle > Rad(20.0f)) result = 1;
    }
    ts_PushInt(ts, thread, result);
}

// Registers Animal__UpdateHeadControl with the animation mixer, switched off, and looks up what it needs for this type.
void Animal__InitHeadControl(ts_Actor* ts, int thread)
{
    CSimple* self = Self(ts);
    int handle = 0;
    AnimMixer__AddAnimation(self->ts->mixer, (void*)Animal__UpdateHeadControl, (int)self, 3, 8, 0, &handle);
    self->ts->scriptFlags &= ~kHeadControl;
    switch (self->actorType) {
    case ACTOR_FROG:
        CActor__GetBoneMatrix(self, "head", &frogHead);
        CActor__GetBoneMatrix(self, "spine3", &frogSpine);
        Bone__GetParentSpaceMatrix(CActor__GetBoneById(self, frogHead), &frogRest);
        frogTarget = ts_GetVarIndex(self->ts, TS_THREAD_AI, "pWatchTarget");
        frogFrames = ts_GetVarIndex(self->ts, TS_THREAD_AI, "nInterpFrames");
        break;
    case ACTOR_SKUNK:
        CActor__GetBoneMatrix(self, "head", &skunkHead);
        CActor__GetBoneMatrix(self, "spine1", &skunkSpine);
        Bone__GetParentSpaceMatrix(CActor__GetBoneById(self, skunkHead), &skunkRest);
        skunkTarget = ts_GetVarIndex(self->ts, TS_THREAD_AI, "pWatchTarget");
        skunkFrames = ts_GetVarIndex(self->ts, TS_THREAD_AI, "nInterpFrames");
        skunkLastYaw = ts_GetVarIndex(self->ts, TS_THREAD_AI, "fLastHeadYAngle");
        break;
    case ACTOR_BOAR:
        CActor__GetBoneMatrix(self, "head", &boarHead);
        CActor__GetBoneMatrix(self, "spine1", &boarSpine);
        Bone__GetParentSpaceMatrix(CActor__GetBoneById(self, boarHead), &boarRest);
        boarTarget = ts_GetVarIndex(self->ts, TS_THREAD_AI, "pWatchTarget");
        boarFrames = ts_GetVarIndex(self->ts, TS_THREAD_AI, "nInterpFrames");
        boarLastYaw = ts_GetVarIndex(self->ts, TS_THREAD_AI, "fLastHeadYAngle");
        break;
    case ACTOR_BEAR:
        CActor__GetBoneMatrix(self, "head", &bearHead);
        CActor__GetBoneMatrix(self, "spine4", &bearSpine);
        Bone__GetParentSpaceMatrix(CActor__GetBoneById(self, bearHead), &bearRest);
        bearTarget = ts_GetVarIndex(self->ts, TS_THREAD_AI, "pWatchTarget");
        bearFrames = ts_GetVarIndex(self->ts, TS_THREAD_AI, "nInterpFrames");
        bearLastYaw = ts_GetVarIndex(self->ts, TS_THREAD_AI, "fLastHeadYAngle");
        break;
    case ACTOR_BEAVER:
        CActor__GetBoneMatrix(self, "head", &beaverHead);
        CActor__GetBoneMatrix(self, "spine4", &beaverSpine);
        Bone__GetParentSpaceMatrix(CActor__GetBoneById(self, beaverHead), &beaverRest);
        beaverTarget = ts_GetVarIndex(self->ts, TS_THREAD_AI, "pWatchTarget");
        beaverFrames = ts_GetVarIndex(self->ts, TS_THREAD_AI, "nInterpFrames");
        beaverLastYaw = ts_GetVarIndex(self->ts, TS_THREAD_AI, "fLastHeadYAngle");
        break;
    case ACTOR_GATOR:
        CActor__GetBoneMatrix(self, "head", &gatorHead);
        CActor__GetBoneMatrix(self, "neck", &gatorNeck);
        Bone__GetParentSpaceMatrix(CActor__GetBoneById(self, gatorHead), &gatorRest);
        gatorTarget = ts_GetVarIndex(self->ts, TS_THREAD_AI, "pWatchTarget");
        gatorFrames = ts_GetVarIndex(self->ts, TS_THREAD_AI, "nInterpFrames");
        break;
    }
}
}

// The entry of the head control in a mixer. As a parameter the address of the function would leave the loop.
static inline AnimMixerEntry* FindHeadControl(AnimMixer* mixer)
{
    AnimMixerEntry* entry = 0;
    for (unsigned i = 0; i < mixer->count; i++) {
        if (mixer->entries[i].func == (void*)Animal__UpdateHeadControl) {
            entry = &mixer->entries[i];
            break;
        }
    }
    return entry;
}

extern "C" {
// Switches the head control on or off. The head then blends to its new direction over a few frames.
void Animal__EnableHeadControl(ts_Actor* ts, int thread)
{
    int on = ts_PopInt(ts, thread) != 0;
    CSimple* self = Self(ts);
    if (((self->ts->scriptFlags >> 23) & 1) == on) return;
    self->ts->scriptFlags ^= kHeadControl;
    AnimMixerEntry* entry = FindHeadControl(self->ts->mixer);
    if (on) entry->priority = 0;
    else entry->priority = 3;
    AnimPoseChannel* channel = ts->mixer->pose->channels;
    if (channel[3].func == entry->func) channel[3].priority = entry->priority;
    int framesVar = -1, lastYawVar = -1, frames = 0;
    switch (self->actorType) {
    case ACTOR_FROG: frames = 2; framesVar = frogFrames; break;
    case ACTOR_SKUNK: frames = 4; framesVar = skunkFrames; lastYawVar = skunkLastYaw; break;
    case ACTOR_BOAR: frames = 4; framesVar = boarFrames; lastYawVar = boarLastYaw; break;
    case ACTOR_BEAR: frames = 4; framesVar = bearFrames; lastYawVar = bearLastYaw; break;
    case ACTOR_BEAVER: frames = 4; framesVar = beaverFrames; lastYawVar = beaverLastYaw; break;
    case ACTOR_GATOR: framesVar = gatorFrames; frames = 8; break;
    }
    ts_SetVarIntByIndex(self->ts, TS_THREAD_AI, framesVar, frames);
    if (lastYawVar != -1) ts_SetVarFloatByIndex(self->ts, TS_THREAD_AI, lastYawVar, 0.0f);
}

// Turns the head to the actor in the script variable pWatchTarget, relative to the spine and within the limits of the type.
// Called by the animation mixer.
void Animal__UpdateHeadControl(CSimple* self)
{
    int head = 0xff, spine = 0xff;
    Mtx44* rest = 0;
    int targetVar = -1, framesVar = -1, lastYawVar = -1;
    float pitchMin = 3.39e38f, pitchMax = 3.39e38f, yawMin = 3.39e38f, yawMax = 3.39e38f;
    switch (self->actorType) {
    case ACTOR_FROG:
        rest = &frogRest;
        head = frogHead;
        spine = frogSpine;
        targetVar = frogTarget;
        framesVar = frogFrames;
        pitchMin = Rad(-30.0f);
        pitchMax = Rad(60.0f);
        yawMin = Rad(-60.0f);
        yawMax = Rad(60.0f);
        break;
    case ACTOR_SKUNK:
        rest = &skunkRest;
        head = skunkHead;
        spine = skunkSpine;
        targetVar = skunkTarget;
        framesVar = skunkFrames;
        lastYawVar = skunkLastYaw;
        pitchMin = Rad(-30.0f);
        pitchMax = Rad(60.0f);
        yawMin = Rad(-80.0f);
        yawMax = Rad(80.0f);
        break;
    case ACTOR_BOAR:
        rest = &boarRest;
        head = boarHead;
        spine = boarSpine;
        targetVar = boarTarget;
        framesVar = boarFrames;
        lastYawVar = boarLastYaw;
        pitchMin = Rad(-30.0f);
        pitchMax = Rad(60.0f);
        yawMin = Rad(-40.0f);
        yawMax = Rad(40.0f);
        break;
    case ACTOR_BEAR:
        rest = &bearRest;
        head = bearHead;
        spine = bearSpine;
        targetVar = bearTarget;
        framesVar = bearFrames;
        lastYawVar = bearLastYaw;
        pitchMin = Rad(-30.0f);
        pitchMax = Rad(15.0f);
        yawMin = Rad(-40.0f);
        yawMax = Rad(40.0f);
        break;
    case ACTOR_BEAVER:
        rest = &beaverRest;
        head = beaverHead;
        spine = beaverSpine;
        targetVar = beaverTarget;
        framesVar = beaverFrames;
        lastYawVar = beaverLastYaw;
        pitchMin = Rad(-15.0f);
        pitchMax = Rad(15.0f);
        yawMin = Rad(-40.0f);
        yawMax = Rad(40.0f);
        break;
    case ACTOR_GATOR:
        rest = &gatorRest;
        head = gatorHead;
        spine = gatorNeck;
        targetVar = gatorTarget;
        framesVar = gatorFrames;
        pitchMin = Rad(-30.0f);
        pitchMax = Rad(30.0f);
        yawMin = Rad(-45.0f);
        yawMax = Rad(45.0f);
        break;
    }

    Vec3f headPos = BoneWorldPosition(self, head);
    CActor* target = (CActor*)ts_GetVarIntByIndex(self->ts, TS_THREAD_AI, targetVar);
    if (!target) return;
    Vec3f d = target->Pos() - headPos;
    float yaw = Atan2(d.x, d.z);
    float pitch = Atan2(-d.y, LenXZ(d));
    Mat33 rot;
    rot.Set(*(Mtx44*)CActor__GetBoneById(self, spine));
    rot = Product(rot, self->Rot());
    Vec3f forward;
    forward = rot.Fwd();
    float spineYaw = Atan2(forward.x, forward.z);
    float spinePitch = Atan2(-forward.y, LenXZ(forward));
    yaw = WrapPi(yaw - spineYaw);
    pitch = WrapPi(pitch - spinePitch);
    pitch = Max(pitch, pitchMin);
    pitch = Min(pitch, pitchMax);
    yaw = Max(yaw, yawMin);
    yaw = Min(yaw, yawMax);

    int frames = ts_GetVarIntByIndex(self->ts, TS_THREAD_AI, framesVar);
    if (lastYawVar != -1) {
        // Also blend when the yaw jumps by more than 45 degrees.
        if (frames <= 1 && Abs(yaw - ts_GetVarFloatByIndex(self->ts, TS_THREAD_AI, lastYawVar)) > Rad(45.0f)) frames = 4;
        ts_SetVarFloatByIndex(self->ts, TS_THREAD_AI, lastYawVar, yaw);
    }
    if (frames > 1) {
        // Go one of the remaining steps from where the head points now.
        Mat33 headRot;
        headRot.Set(*(Mtx44*)CActor__GetBoneById(self, head));
        headRot = Product(headRot, self->Rot());
        Vec3f headForward;
        headForward = headRot.Fwd();
        float headYaw = Atan2(headForward.x, headForward.z);
        float headPitch = Atan2(-headForward.y, LenXZ(headForward));
        headYaw = WrapPi(headYaw - spineYaw);
        headPitch = WrapPi(headPitch - spinePitch);
        yaw = headYaw + WrapPi(yaw - headYaw) / (float)frames;
        pitch = headPitch + WrapPi(pitch - headPitch) / (float)frames;
        ts_SetVarIntByIndex(self->ts, TS_THREAD_AI, framesVar, frames - 1);
    }

    Mtx44 turn;
    turn.SetRotZ(yaw);
    turn.RotateX(pitch);
    void* bone = CActor__GetBoneById(self, head);
    Mtx44 place;
    place.Mul(turn, *rest);
    Bone__SetParentSpaceMatrix(bone, &place);
}

// Puts the actor on its path and chooses the direction that leads away from the scary actor, or forwards without one. Pushes
// the new heading. A script flag, another one for each type, tells that it runs backwards along the path.
void Animal__StartRunFromScaryActor(ts_Actor* ts, int thread)
{
    CFloater* self = (CFloater*)Self(ts);
    CActor* scary = (CActor*)ts_PopInt(ts, thread);
    Vec3f from;
    if (scary) from = scary->pos;
    else from = self->CActor::pos - self->rot.Fwd();
    PathFollower& follower = *self;
    Path* path = follower.path;
    if (!path) {
        ts_PushFloat(ts, thread, self->angles.y);
        return;
    }
    unsigned backwards = 0;
    float distance = path->GetNearestDistance(self->CActor::pos);
    self->PathFollower_v12(distance);
    self->CActor::pos = path->EvaluateAtDistance(distance);
    Vec3f dir = path->GetTangentAtDistance(distance);
    switch (self->actorType) {
    case ACTOR_BEAVER: backwards = 8; break;
    case ACTOR_BEAR:
    case ACTOR_SQUIRREL: backwards = 0x20; break;
    case ACTOR_SKUNK: backwards = 0x10; break;
    }
    int hasScary = scary != 0;
    if (hasScary && !Path__IsClosed(path) && (distance < 5.0f || distance > CPath__GetLength(path) - 5.0f)) {
        // Near an end of an open path: run to the other one.
        if (distance < CPath__GetLength(path) - distance) self->ts->scriptFlags &= ~backwards;
        else self->ts->scriptFlags |= backwards;
    } else if (!Path__IsClosed(path) && distance < 0.5f) {
        self->ts->scriptFlags &= ~backwards;
    } else if (!Path__IsClosed(path) && distance > CPath__GetLength(path) - 0.5f) {
        self->ts->scriptFlags |= backwards;
    } else {
        Vec3f away = self->CActor::pos - from;
        if (!(Dot(dir, away) < 0.0f)) self->ts->scriptFlags &= ~backwards;
        else self->ts->scriptFlags |= backwards;
    }
    float heading = Atan2(dir.x, dir.z);
    if (self->ts->scriptFlags & backwards) heading = WrapPi(heading + lbl_80406F68);
    ts_PushFloat(ts, thread, heading);
}

void Animal__GetEnemyGroupCount(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, EnemyGroup__CountLeft(ts_PopInt(ts, thread))); }

void Animal__IsActorExplodingBarrel(ts_Actor* ts, int thread)
{
    ts_PushInt(ts, thread, ((CSimple*)ts_PopActor(ts, thread, 0))->actorType == ACTOR_EXPLODINGBARREL);
}

void Animal__Debug() {}

// The first argument chooses between the bear itself and the dead tree of the second, an actor.
void Bear__HasCatapultTarget(ts_Actor* ts, int thread)
{
    int own = ts_PopInt(ts, thread) != 0;
    CActor* other = (CActor*)ts_PopInt(ts, thread);
    int result = 0;
    CSimple* self = Self(ts);
    if (own) {
        result = self->hasTarget;
    } else if (other) {
        CSimple* tree = (CSimple*)ts_GetVarInt(other->ts, TS_THREAD_AI, "pDeadTree");
        if (tree && tree->hasTarget) result = 1;
    }
    ts_PushInt(ts, thread, result);
}

// Throws the avatar 5 units forward, seen from the bear.
void Bear__RammedAvatar(ts_Actor* ts, int thread)
{
    CActor* avatar = (CActor*)ts_PopInt(ts, thread);
    Vec3f to = ts->actorInfo.actor->rot.Fwd();
    to *= 5.0f;
    to += avatar->pos;
    CAvatar__JumpToWithHeight(avatar, &to, 3.0f);
}

// Pushes x and z of the point 1.5 units from the beehive, away from its dead tree, or towards the bear if it has none.
void Bear__GetBeehiveTarget(ts_Actor* ts, int thread)
{
    CActor* hive = (CActor*)ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    CActor* tree = (CActor*)ts_GetVarInt(hive->ts, TS_THREAD_AI, "pDeadTree");
    Vec3f to;
    if (tree) to = hive->pos - tree->pos;
    else to = self->pos - hive->pos;
    Vec3f& v = to;
    v.y = 0.0f;
    v.Normalize();
    to *= 1.5f;
    to += hive->pos;
    ts_PushFloat(ts, thread, to.x);
    ts_PushFloat(ts, thread, v.z);
}

// Pushes the nearest avatar if its neck is in reach of a hand, else 0. Argument: 0 the right hand, 1 the left hand, 2 the right
// hand with the shorter reach of the left one.
void Bear__GrabTak(ts_Actor* ts, int thread)
{
    int attack = ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    if (bearRightHand == 0xff) {
        CActor__GetBoneMatrix(self, "handright", &bearRightHand);
        CActor__GetBoneMatrix(self, "handleft", &bearLeftHand);
    }
    int hand;
    float reach;
    switch (attack) {
    case 0:
    default: hand = bearRightHand; reach = 1.8f; break;
    case 1: hand = bearLeftHand; reach = 1.2f; break;
    case 2: hand = bearRightHand; reach = 1.2f; break;
    }
    FindNearestEvent nearest;
    nearest.found = 0;
    nearest.range = 3.39e38f;
    nearest.pos = self->pos;
    SendEvent(&gEvents, EVENT_TO_AVATARS | EVENT_FIND_NEAREST_AVATAR, &nearest, self, 0);
    CActor* avatar = nearest.found;
    U8 neck;
    CActor__GetBoneMatrix(avatar, "neck", &neck);
    Vec3f neckPos = BoneWorldPosition(avatar, neck);
    Vec3f handPos = BoneWorldPosition(self, hand);
    Vec3f d = neckPos - handPos;
    if (d.Length() > reach) avatar = 0;
    ts_PushInt(ts, thread, (int)avatar);
}

// Pushes the last link of the beehive's chain away from the bear.
void Bear__SwingBeehive(ts_Actor* ts, int thread)
{
    CActor* hive = (CActor*)ts_PopInt(ts, thread);
    Vec3f force = hive->pos - ts->actorInfo.actor->pos;
    force.Normalize();
    SetY(force, 0.0f);
    force *= 100.0f;
    ModelBoneChain* chain = hive->chains->first;
    chain->SetForce(chain->count - 1, force);
}

// Pushes three times in seconds, shorter ones after a bounce from a low fall.
void Bear__SetTrampolineDelayTimes(ts_Actor* ts, int thread)
{
    CWorld* world = gWorld;
    CAvatar* avatar = 0;
    if (world->numPlayers) avatar = world->players[0];
    TrampolineStateCopy state;
    CopyTrampolineState(&state, &((AvatarModeRoam*)(AvatarMode*)avatar->modes[AVATAR_MODE_ROAM])->trampoline);
    float first, second, third;
    switch (state.bounce) {
    case 2: first = 3.0f; second = 3.2f; third = 2.5f; break;
    case 1: first = 2.5f; second = 2.8f; third = 2.1f; break;
    case 0:
    default: first = 1.8f; second = 2.2f; third = 1.5f; break;
    }
    ts_PushFloat(ts, thread, first);
    ts_PushFloat(ts, thread, second);
    ts_PushFloat(ts, thread, third);
}
}

// Turns a heading by 30 degrees to a random side.
static inline void Veer(float& heading)
{
    if (Rand__FloatInclusive((int*)&lbl_80405F88) < 0.5f) heading -= Rad(30.0f);
    else heading += Rad(30.0f);
}
static inline float Heading(const CSimple* actor) { return Y(actor->angles); }
static inline ActorInterface* Interface(CActor* actor) { return (ActorInterface*)(CollisionInterface*)actor->collision; }

extern "C" {
// Throws the actor that the boar ran into 5 units away, to a random side of its heading unless the second argument is set.
// An avatar loses health, and a sheep that it carries is thrown too. An exploder breaks.
void Boar__RammedActor(ts_Actor* ts, int thread)
{
    CMover* other = (CMover*)ts_PopInt(ts, thread);
    int straight = ts_PopInt(ts, thread) != 0;
    CSimple* self = Self(ts);
    if (IsType(other, kClass_Exploder)) {
        CExploder__Break(other, &self->vel);
        return;
    }
    if (!IsType(other, kClass_Mover) && !IsType(other, kClass_Avatar)) return;
    if (IsType(other, kClass_Pickup)) return;
    float heading = Heading(self);
    if (!straight) Veer(heading);
    Vec3f to(sinf(heading), 0.0f, cosf(heading));
    to *= 5.0f;
    to += other->CActor::pos;
    if (IsType(other, kClass_Mover)) {
        CMover__JumpTo((char*)other, &to, 5.0f);
        other->ballistic.active = 0;
    } else {
        CAvatar* avatar = (CAvatar*)(CActor*)other;
        if (avatar->mode != AVATAR_MODE_ROAM) return;
        CAvatar__AdjustHealth(avatar, -0.4f);
        if (avatar->healthState <= 2) CAvatar__JumpToWithHeight(avatar, &to, 3.0f);
        if (AvatarModeRoam__GetStateId(avatar->modes[avatar->mode]) == AVATAR_ROAM_SHEEP && avatar->held) {
            heading = Heading(self);
            Veer(heading);
            to.Set(sinf(heading), 0.0f, cosf(heading));
            to *= 3.75f;
            to += avatar->pos;
            CEventDispatcher__SendTo(&gEvents, 0x300c8, 0, self, avatar->held);
            CSimple* sheep = (CSimple*)(CActor*)avatar->held;
            // The sheep does not collide with the avatar on its way.
            sheep->ignoreInterface = Interface(avatar);
            if (sheep->ignoreInterface) {
                sheep->ignoreActor = sheep->ignoreInterface->ActorInterface_v05();
                sheep->ignoredActor = sheep->ignoreInterface->ActorInterface_v05();
                if (lbl_80405708) sheep->ignoredActor->deathEvents |= lbl_80405708;
            } else {
                sheep->ignoreActor = 0;
                sheep->ignoredActor = 0;
            }
            CMover__JumpTo((char*)(CActor*)avatar->held, &to, 8.0f);
            ((CMover*)(CActor*)avatar->held)->ballistic.active = 0;
        }
    }
    CEventDispatcher__SendTo(&gEvents, 0x300c8, 0, self, other);
}

// Next point on the way to an actor, 0.1 units ahead. If that is inside a circle, the boar stays where it is, or goes 0.5 units
// towards the centre when it is still outside. Arguments: the actor, x and z of the centre, the squared radius. Pushes x, z, and
// whether the point was inside.
void Boar__CheckFollowStink(ts_Actor* ts, int thread)
{
    CActor* target = (CActor*)ts_PopInt(ts, thread);
    int stopped = 0;
    Vec3f center(0.0f, 0.0f, 0.0f);
    Vec3f& c = center;
    c.x = ts_PopFloat(ts, thread);
    c.z = ts_PopFloat(ts, thread);
    float radiusSq = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    Vec3f p;
    Vec3f d = target->pos - self->pos;
    if (LenSqXZ(d) < 0.1f * 0.1f) {
        p = target->pos;
    } else {
        d.Normalize();
        d *= 0.1f;
        p = self->pos + d;
    }
    if (DistSqXZ(p, center) < radiusSq) {
        p = self->pos;
        stopped = 1;
        if (DistSqXZ(self->pos, center) > radiusSq * (0.95f * 0.95f)) {
            d = center - self->pos;
            d.Normalize();
            d *= 0.5f;
            p += d;
        }
    }
    ts_PushFloat(ts, thread, p.x);
    ts_PushFloat(ts, thread, p.z);
    ts_PushInt(ts, thread, stopped);
}
}

static inline float Along(float from, float length, float dir) { return from + length * dir; }

extern "C" {
// Next point on the way to the place 2 units before an actor, for a boar that must stay in a circle. Arguments: the actor, x and
// z of the centre, the squared radius. Pushes x, z, and 0 if it has to wait where it is.
void Boar__GetHitMoveToPos(ts_Actor* ts, int thread)
{
    CActor* target = (CActor*)ts_PopInt(ts, thread);
    Vec3f center;
    ZeroVec(center);
    Vec3f& c = center;
    c.x = ts_PopFloat(ts, thread);
    c.z = ts_PopFloat(ts, thread);
    float radiusSq = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    Vec3f d = self->pos - target->pos;
    d.Normalize();
    d *= 2.0f;
    Vec3f p = target->pos + d;
    int canMove = 1;
    float goalSq = LenSqXZ(p - center);
    float selfSq = LenSqXZ(self->pos - center);
    if (goalSq < radiusSq || goalSq < selfSq) {
        ts_PushFloat(ts, thread, p.x);
        ts_PushFloat(ts, thread, p.z);
        ts_PushInt(ts, thread, 1);
        return;
    }
    float fromTarget = AngleXZ(self->pos, target->pos);
    float angle = WrapPi(AngleXZ(self->pos, center) - fromTarget);
    if (Abs(angle) < Rad(30.0f)) {
        if (selfSq < radiusSq) {
            // Go straight on to where the line leaves the circle.
            float inside = sqrtf(radiusSq) - sqrtf(selfSq);
            float whole = sqrtf(goalSq) - sqrtf(selfSq);
            float t = inside / whole;
            t *= 0.95f;
            p = self->pos + (p - self->pos) * t;
        } else {
            p = self->pos;
            canMove = 0;
        }
    } else {
        // Go around the centre, 2 units along the arc.
        float radius = sqrtf(selfSq);
        float step = lbl_80406F6C * (2.0f / ((lbl_80406F68 + lbl_80406F68) * radius));
        const Vec3f& to = target->pos;
        const Vec3f& around = center;
        float heading = Atan2(to.x - around.x, to.z - around.z);
        if (angle >= 0.0f) heading -= step;
        else heading += step;
        float x = center.x;
        p.x = Along(x, radius, sinf(heading) * 0.95f);
        float z = around.z;
        p.z = Along(z, radius, cosf(heading) * 0.95f);
    }
    ts_PushFloat(ts, thread, p.x);
    ts_PushFloat(ts, thread, p.z);
    ts_PushInt(ts, thread, canMove);
}

// The boar does not collide with the sheep that an avatar carries.
void Boar__IgnoreCarriedSheep(ts_Actor* ts, int thread)
{
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    CSimple* self = Self(ts);
    if (!IsType(avatar, kClass_Avatar)) return;
    if (avatar->mode != AVATAR_MODE_ROAM) return;
    if (AvatarModeRoam__GetStateId(avatar->modes[avatar->mode]) != AVATAR_ROAM_SHEEP) return;
    ActorInterface* sheep = (CSimple*)(CActor*)avatar->held;
    self->ignoreInterface = sheep;
    if (sheep) {
        self->ignoreActor = sheep->ActorInterface_v05();
        CActor* actor = self->ignoreInterface->ActorInterface_v05();
        U32 events = lbl_80405708;
        self->ignoredActor = actor;
        if (events) actor->deathEvents |= events;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

// Pushes the point where a leap of the gator to the front ends, 30 degrees up at 10 units per second. If there is no water, the
// point is 0, 0, 0 and kGatorOverLand is set.
void Gator__GetLeaperGuard2Position(ts_Actor* ts, int thread)
{
    CMover* self = (CMover*)Self(ts);
    Vec3f p = self->CActor::pos;
    Vec3f& angles = self->angles;
    Vec3f vel(sinf(angles.y), 0.0f, cosf(angles.y));
    float pitch = 0.5235987306f;
    vel *= cosf(pitch) * 10.0f;
    vel.y = sinf(pitch) * 10.0f;
    float time = MathUtil__BallisticTimeToHeight(0.0f, 0.0f, vel.y, self->gravity);
    Vec3f& v = vel;
    v.y = 0.0f;
    p += vel * time;
    WaterHit hit;
    Segment probe(p, p);
    Vec3f& landing = p;
    probe.a.y = landing.y + 5.0f;
    probe.b.y = landing.y - 5.0f;
    if (!Water__CastSegment(gWater, &probe, &hit, 0) && SplashMgr_CastSegment(gSplashes, &probe, &hit, 0) == -1) {
        ZeroVec(p);
        self->ts->scriptFlags |= kGatorOverLand;
    }
    PushVec(ts, thread, p);
}

// Starts the leap of the gator at an actor, 30 degrees up at 10 units per second, aimed at where the actor will be. Splashes where
// it leaves the water. Pushes the height of the nose.
void Gator__Leap(ts_Actor* ts, int thread)
{
    CActor* target = (CActor*)ts_PopInt(ts, thread);
    CMover* self = (CMover*)Self(ts);
    const Vec3f* center = ((CProtagonist*)target)->box.pos;
    Vec3f aim(center->x, center->y, center->z);
    aim += target->vel * 0.5f * (LenXZ(aim - self->CActor::pos) * 0.1f);
    Vec3f vel = aim - self->CActor::pos;
    Vec3f& v = vel;
    v.y = 0.0f;
    vel.Normalize();
    float pitch = 0.52359873f;
    vel *= cosf(pitch) * 10.0f;
    vel.y = sinf(pitch) * 10.0f;
    self->vel = vel;
    MathUtil__StartBallisticPath(&self->ballistic, &self->CActor::pos, &self->vel, self->gravity);
    CSimple__SetAngleY(self, Yaw(self->vel));
    CSimple__SetAngleX(self, Pitch(self->vel));

    self->ignoreInterface = Interface(target);
    if (self->ignoreInterface) {
        self->ignoreActor = self->ignoreInterface->ActorInterface_v05();
        self->ignoredActor = self->ignoreInterface->ActorInterface_v05();
        if (lbl_80405708) self->ignoredActor->deathEvents |= lbl_80405708;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
    self->ts->scriptFlags &= ~kGatorHasBitten;

    U8 nose;
    CActor__GetBoneMatrix(self, "nose", &nose);
    Vec3f nosePos = CActor__GetBonePos(self, nose);
    WaterHit hit;
    Segment probe(nosePos, self->CActor::pos);
    probe.a += probe.a - probe.b;
    if (Water__CastSegment(gWater, &probe, &hit, 0) || SplashMgr_CastSegment(gSplashes, &probe, &hit, 0) != -1)
        SplashSpawner__Spawn(gWorld->splashes, 0, &hit.pos);
    ts_PushFloat(ts, thread, nosePos.y);
}

// Runs in every frame of a leap. Arguments: the target, and the height below which the water is looked for. Bites the target when
// the nose is within 1 unit of it. Pushes 0 in flight, 2 in the water, 3 on the ground.
void Gator__CheckLeap(ts_Actor* ts, int thread)
{
    CProtagonist* target = (CProtagonist*)ts_PopInt(ts, thread);
    float probeBelow = ts_PopFloat(ts, thread);
    CMover* self = (CMover*)Self(ts);
    CSimple__SetAngleY(self, Yaw(self->vel));
    CSimple__SetAngleX(self, Pitch(self->vel));
    if (!(self->ts->scriptFlags & kGatorHasBitten)) {
        U8 nose;
        CActor__GetBoneMatrix(self, "nose", &nose);
        Vec3f nosePos = CActor__GetBonePos(self, nose);
        const Vec3f* center = target->box.pos;
        Vec3f to(center->x, center->y, center->z);
        Vec3f d = nosePos - to;
        if (LenSq(d) < 1.0f) {
            CEventDispatcher__SendTo(&gEvents, 0x300ad, 0, self, target);
            self->ts->scriptFlags |= kGatorHasBitten;
            self->sounds->PlaySoundNoOffset("gator_bite");
        }
    }
    if (Y(self->vel) < 0.0f && self->collisionParticipating != -1) {
        self->collisionParticipating = -1;
        CSimple__UpdateCollisionMask(self);
    }
    int result = 0;
    const Vec3f& vel = self->vel;
    self->requestedVel.x = vel.x;
    self->requestedVel.z = vel.z;
    if (Y(self->vel) < 0.0f) {
        U8 nose;
        CActor__GetBoneMatrix(self, "nose", &nose);
        Vec3f nosePos = CActor__GetBonePos(self, nose);
        if (!(self->ts->scriptFlags & kGatorOverLand) && nosePos.y < probeBelow) {
            WaterHit hit;
            Segment probe(nosePos, nosePos);
            probe.a.y = nosePos.y + 5.0f;
            if (Water__CastSegment(gWater, &probe, &hit, 0) || SplashMgr_CastSegment(gSplashes, &probe, &hit, 0) != -1) {
                self->ts->scriptFlags ^= kGatorSplashed;
                result = 2;
                Vec3f p = self->CActor::pos;
                p.y = hit.pos.y;
                SplashSpawner__Spawn(gWorld->splashes, 0, &p);
            }
        }
        if (self->ts->scriptFlags & kGatorOverLand) {
            gCollision->pool.Rewind();
            CQueryXZ query;
            query.includeMask = kLayerC0000000;
            query.Above(nosePos, 0.25f);
            if (gCollision->Find(&query)) {
                if (nosePos.y - query.end.y < 0.25f) {
                    result = 3;
                    self->vel = lbl_803D613C;
                    CSimple__ClearRotateToAngle(self);
                    CSimple__RotateToXAngle(self, 0.0f, 0.1f, 0.0f);
                }
            }
        }
    }
    if (result) self->ballistic.active = 0;
    ts_PushInt(ts, thread, result);
}

// Pushes 0 if the actor is in the clear water of Hotfoot Springs, else 1.
void DeathGator__IsWaterValid(ts_Actor* ts, int thread)
{
    CActor* actor = (CActor*)ts_PopInt(ts, thread);
    int isValid = 1;
    if (gWorld->setup->level == LEVEL_ST2RAB) {
        if (!waterProbeIsSet) {
            waterProbe.Set(0.0f, 5.0f, 0.0f);
            waterProbeIsSet = 1;
        }
        Segment probe(actor->pos - waterProbe, actor->pos + waterProbe);
        char* water = 0;
        WaterHit hit;
        Vec3f flow;
        if (Water__CastSegment(gWater, &probe, &hit, 0)) {
            water = hit.mesh->instanceInfo->name;
        } else {
            int pool = SplashMgr_CastSegment(gSplashes, &probe, &flow, &flow);
            if (pool != -1) water = ((WaterPool*)Water__GetPool(gSplashes, pool))->name;
        }
        if (water && gWorld->setup->level == LEVEL_ST2RAB && !strcasecmp(water, "clear_water")) isValid = 0;
    }
    ts_PushInt(ts, thread, isValid);
}
}
