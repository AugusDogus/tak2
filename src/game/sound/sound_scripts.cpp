// Script natives for sound effects and voice-overs, and a few others: actor checks, device ids, avatar launches, preloading.
#define OWNS_80093D68
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/files.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/world.h"

static inline int IsActor(const CActor* actor) {
    for (ActorListNode* node = gActorMgr->all.head; node; node = node->next)
        if (actor == node->actor) return 1;
    return 0;
}

// True while the queue plays a stream; lines that wait are in queue.requests.
static inline bool HasStream(const StreamQueue& queue) {
    bool has = true;
    if (!queue.stream) has = false;
    return has;
}

// Place of the instance in the world. mtx.Pos() reads it through another address.
static inline Vec3f Position(const ts_Actor* ts) { return Vec3f(ts->mtx.m[3][0], ts->mtx.m[3][1], ts->mtx.m[3][2]); }

// These two take references to the vectors: DistSq and Yaw of math/geom.h give other code here.
static inline float DistanceSq(const Vec3f& a, const Vec3f& b) {
    Vec3f d = a - b;
    return LenSq(d);
}
static inline float Heading(const Vec3f& from, const Vec3f& to) { return Atan2(to.x - from.x, to.z - from.z); }

extern "C" {
// The handle of the started sound goes to *handle. Without one the sound is not tracked.
int PlaySfx2D(const char* name, float volume, S32* handle, float pitch) asm("Sfx__Play2D");
int PlaySfx3D(const char* name, CActor* source, float volume, float pitch, S32* handle) asm("Sfx__Play3D");

// Pushes 1 if the popped pointer is an actor that still exists and is no pickup that has been taken.
void CheckActorValid(ts_Actor* ts, int thread) {
    CActor* actor = (CActor*)ts_PopInt(ts, thread);
    int valid = IsActor(actor);
    if (valid && IsType(actor, kClass_Pickup) && ((CPickup*)actor)->taken) valid = 0;
    ts_PushInt(ts, thread, valid);
}

// Pushes the position of an actor and its squared distance to the one that runs the script.
// No actor or a pickup that has been taken gives 0, 0, 0 and 10000.
void GetEnvActorPosition(ts_Actor* ts, int thread) {
    CActor* actor = (CActor*)ts_PopInt(ts, thread);
    if (actor == 0 || (IsType(actor, kClass_Pickup) && ((CPickup*)actor)->taken != 0)) {
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 10000.0f);
        return;
    }
    Vec3f pos = actor->pos;
    Vec3f& p = pos;
    float distSq = DistanceSq(Position(ts), p);
    ts_PushFloat(ts, thread, p.x);
    ts_PushFloat(ts, thread, p.y);
    ts_PushFloat(ts, thread, p.z);
    ts_PushFloat(ts, thread, distSq);
}

void Device__GetID(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, ((CDevice*)ts->actorInfo.actor)->id);
}

void Sound__Play2DSfx(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    PlaySfx2D(name, ts_PopFloat(ts, thread), 0, 0.0f);
    if (owned && name) delete[] name;
}

// Pushes the handle of the sound, 0 if it could not start.
void Sound__Play2DSfxLoop(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float volume = ts_PopFloat(ts, thread);
    S32 handle = 0;
    PlaySfx2D(name, volume, &handle, 0.0f);
    ts_PushInt(ts, thread, handle);
    if (owned && name) delete[] name;
}

void Sound__Play3DSfx(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    PlaySfx3D(name, self, ts_PopFloat(ts, thread), 0.0f, 0);
    if (owned && name) delete[] name;
}

// Starts the sound only if the one of the given handle has ended. Pushes the handle of the sound that plays.
void Sound__Play3DSfxExclusive(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float volume = ts_PopFloat(ts, thread);
    int current = ts_PopInt(ts, thread);
    int playing = Sound__IsHandlePlaying(current);
    if (playing) {
        ts_PushInt(ts, thread, current);
    } else {
        S32 handle = playing;
        PlaySfx3D(name, self, volume, 0.0f, &handle);
        ts_PushInt(ts, thread, handle);
    }
    if (owned && name) delete[] name;
}

// Pushes the handle of the sound, 0 if it could not start.
void Sound__Play3DSfxLoop(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float volume = ts_PopFloat(ts, thread);
    S32 handle = 0;
    PlaySfx3D(name, self, volume, 0.0f, &handle);
    ts_PushInt(ts, thread, handle);
    if (owned && name) delete[] name;
}

void Sound__PlayVoiceOver(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    VoiceOverDB__Play(&gVoiceOver, name, 0);
    if (owned && name) delete[] name;
}

// The flags are those of CWorld__PlayVoiceOver. The line ANT_310 also starts step 22 of the first player's scripted moves.
void Sound__PlayVoiceOverFlags(ts_Actor* ts, int thread) {
    int flags = ts_PopInt(ts, thread);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    VoiceOverDB__Play(&gVoiceOver, name, flags);
    if (!strcasecmp(name, "ANT_310")) AvatarInteractState__Start((char*)&gWorld->GetPlayer(0)->interactMode.state, 22);
    if (owned && name) delete[] name;
}

void Sound__KillVoiceOver() {
    CSoundMgr* sound = gSound;
    StreamQueue* dialog = &sound->dialog;
    int waiting = sound->dialog.requests.count;
    if (HasStream(*dialog) + waiting > 0) StreamQueue__Kill(dialog);
}

// Pushes 1 also while a line only waits in the queue.
void Sound__IsVoiceOverPlaying(ts_Actor* ts, int thread) {
    CSoundMgr* sound = gSound;
    int playing = 0;
    int waiting = sound->dialog.requests.count;
    if (HasStream(sound->dialog) + waiting > 0) playing = 1;
    ts_PushInt(ts, thread, playing);
}

void Sound__Kill2DSfxLoop(ts_Actor* ts, int thread) {
    S32 handle = ts_PopInt(ts, thread);
    if (handle) SfxLoop__Stop(&handle);
}

void Sound__Kill3DSfxLoop(ts_Actor* ts, int thread) {
    S32 handle = ts_PopInt(ts, thread);
    if (handle) SfxLoop__Stop(&handle);
}

void Sound__ChangePitch(ts_Actor* ts, int thread) {
    float pitch = ts_PopFloat(ts, thread);
    int handle = ts_PopInt(ts, thread);
    if (handle) Sound__SetHandlePitch((char*)handle, pitch);
}

void Sound__ChangeVolume(ts_Actor* ts, int thread) {
    float volume = ts_PopFloat(ts, thread);
    int handle = ts_PopInt(ts, thread);
    if (handle) Sound__SetHandleVolume((void*)handle, volume);
}

// Turns an avatar to a point and makes it jump there. The jump rises this high above the start or the point, whichever is higher.
void Launch__AvatarTarget(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    float height = ts_PopFloat(ts, thread);
    Vec3f* target = (Vec3f*)ts_PopInt(ts, thread);
    Vec3f pos = avatar->pos;
    avatar->yaw = WrapPi(Heading(pos, *target));
    CAvatar__JumpToAboveBoth(avatar, target, height);
}

// Loads a database file ahead of its use: the model Replace\NAME.dbl of the data directory if the flag is set, otherwise the file NAME.
void PreloadFile(ts_Actor* ts, int thread) {
    int isModel = 1;
    if (!ts_PopInt(ts, thread)) isModel = 0;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (isModel) LoadModelDBL(&gDataPath, name, 0, 0);
    else dblLoad(name, 0, 0);
    if (owned && name) delete[] name;
}
}
