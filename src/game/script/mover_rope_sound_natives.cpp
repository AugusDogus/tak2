// Script natives: placing movers on the ground, model instances by handle or by name, ropes, sounds and voices.
#include "game/functions.h"
#include "game/actor.h"
#include "game/devices.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/script.h"
#include "game/texture.h"

extern "C" {

// Puts the mover on the ground below it, raised by the height the script passes.
void Mover__PlaceOnGround(ts_Actor* ts, int thread) {
    CMover* mover = (CMover*)ts->actorInfo.actor;
    CActor__PlaceOnGround(mover, ts_PopFloat(ts, thread));
}

// Pitches the mover towards the slope between two points, given as distances along its forward axis.
void Mover__AlignWithGround(ts_Actor* ts, int thread) {
    float second = ts_PopFloat(ts, thread);
    float first = ts_PopFloat(ts, thread);
    CSimple__AlignWithGround((CSimple*)ts->actorInfo.actor, first, second);
}

// The heading of a free direction out of `directions` around the mover: nothing in the way for `distance`, and ground at
// most `drop` below its end.
void Mover__FindBestEscapeAngle(ts_Actor* ts, int thread) {
    float drop = ts_PopFloat(ts, thread);
    float distance = ts_PopFloat(ts, thread);
    int directions = ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, CMover__FindBestEscapeAngle((CMover*)ts->actorInfo.actor, directions, distance, drop));
}

void Mover__SetIgnoreGroundCol(ts_Actor* ts, int thread) {
    CMover* mover = (CMover*)ts->actorInfo.actor;
    int ignore = ts_PopInt(ts, thread);
    mover->ignoreGroundCol = ignore == 1;
}

void Mover__SetPlayerDisplace(ts_Actor* ts, int thread) {
    int displace = ts_PopInt(ts, thread) != 0;
    ((CMover*)ts->actorInfo.actor)->playerDisplace = displace;
}

void Instance__Show(ts_Actor* ts, int thread) { Instance__Show_80275DD0((Instance*)ts_PopInt(ts, thread)); }

void Instance__Hide(ts_Actor* ts, int thread) { Instance__Hide_80275DE0((Instance*)ts_PopInt(ts, thread)); }

void Instance__ShowByName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    Instance* instance = LoadContext__FindInstanceByName(&gDataPath, name, 0, 0);
    if (instance) Instance__Show_80275DD0(instance);
    if (owned && name) delete[] name;
}

void Instance__HideByName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    Instance* instance = LoadContext__FindInstanceByName(&gDataPath, name, 0, 0);
    if (instance) Instance__Hide_80275DE0(instance);
    if (owned && name) delete[] name;
}

// The linker dropped the next three functions, only their constants are left. The bodies are a guess: particle effects at
// the center of an instance, at the top of its box, and at a random place in its box.
void Instance__Dropped1(Instance* instance, const char* name) {
    ParticleEffect__Spawn(name, &instance->center, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

void Instance__Dropped2(Instance* instance, const char* name) {
    ParticleEffect__Spawn(name, &instance->box.hi, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

void Instance__Dropped3(Instance* instance, const char* name) {
    Vec3f range = (instance->box.hi - instance->box.lo) * 0.25f;
    Vec3f pos = instance->center + range;
    ParticleEffect__Spawn(name, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

void Instance__SetAlphaOther(ts_Actor* ts, int thread) {
    Instance* instance = (Instance*)ts_PopInt(ts, thread);
    float alpha = ts_PopFloat(ts, thread);
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    instance->alpha = alpha;
}

// The linker dropped the function here, only its constants are left. The body is a guess: a particle effect near the middle of the box.
void Instance__Dropped4(Instance* instance, const char* name) {
    Vec3f pos = (instance->box.hi + instance->box.lo) * 0.5f;
    Vec3f range = (instance->box.hi - instance->box.lo) * 0.25f;
    pos += range;
    ParticleEffect__Spawn(name, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

void Instance__ExistsByName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (LoadContext__FindInstanceByName(&gDataPath, name, 0, 0) == 0) ts_PushInt(ts, thread, 0);
    else ts_PushInt(ts, thread, 1);
    if (owned && name) delete[] name;
}

// Leaves x on top of the stack, unlike GetPosition.
void Instance__GetCenter(ts_Actor* ts, int thread) {
    Instance* instance = (Instance*)ts_PopInt(ts, thread);
    Vec3f* center = &instance->center;
    ts_PushFloat(ts, thread, center->z);
    ts_PushFloat(ts, thread, center->y);
    ts_PushFloat(ts, thread, instance->center.x);
}

// Scrolls the textures of an instance by (u, v) per second.
void Instance__UVTextureScroll(ts_Actor* ts, int thread) {
    float v = ts_PopFloat(ts, thread);
    float u = ts_PopFloat(ts, thread);
    Instance* instance = (Instance*)ts_PopInt(ts, thread);
    if (!instance->textureAnim) {
        Model* model = Instance__GetModel(instance);
        instance->textureAnim = (TextureAnim*)TextureAnim__CreateForSet(model->textures);
    }
    TextureAnim* anim = instance->textureAnim;
    anim->uSpeed = u;
    TextureAnim__RefreshUvFlag(anim);
    TextureAnim* same = instance->textureAnim;  // without a second variable the code differs
    anim = same;
    anim->vSpeed = v;
    TextureAnim__RefreshUvFlag(anim);
}

void Rope__SetFixedAttach(ts_Actor* ts) { CRope__SetFixedAttach((CRope*)(CActor*)ts->actorInfo.actor); }

// The rope's attach node follows the actor that runs the script.
void Rope__SetMovingAttach(ts_Actor* ts, int thread) {
    CRope* rope = (CRope*)ts_PopActor(ts, thread, 0);
    CRope__SetMovingAttach(rope, &ts->actorInfo.actor->pos);
}

void Rope__ReleaseAttach(ts_Actor* ts, int thread) { CRope__ReleaseAttach((CRope*)ts_PopActor(ts, thread, 0)); }

void Rope__SetGrabable(ts_Actor* ts, int thread) {
    int grabable = ts_PopInt(ts, thread) != 0;
    ((CRope*)ts_PopActor(ts, thread, 0))->grabable = grabable;
}

void Sfx__Init() {}

// In the Sfx and Voice natives a script may pass the number -1 instead of a name for no sound.
void Sfx__Play(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &owned);
    if ((int)sound != -1) actor->sounds->PlaySoundNoOffset(sound);
    if (owned && sound) delete[] sound;
}

void Sfx__PlayAtPos(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &owned);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Vec3f offset;
    Vec3f* p = &offset;
    offset.x = x;
    p->y = y;
    p->z = z;
    if ((int)sound != -1) actor->sounds->PlaySound(sound, &offset);
    if (owned && sound) delete[] sound;
}

void Sfx__PlayAtBone(ts_Actor* ts, int thread) {
    int soundOwned;
    int boneOwned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &soundOwned);
    char* bone = ts_PopString(ts, thread, &boneOwned);
    if ((int)sound != -1) actor->sounds->PlayAtBone(sound, bone);
    if (soundOwned && sound) delete[] sound;
    if (boneOwned && bone) delete[] bone;
}

void Sfx__Stop(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &owned);
    if ((int)sound != -1) actor->sounds->Stop(sound);
    if (owned && sound) delete[] sound;
}

void Sfx__ChangeVolume(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &owned);
    float volume = ts_PopFloat(ts, thread);
    if ((int)sound != -1) actor->sounds->ChangeVolume(sound, volume);
    if (owned && sound) delete[] sound;
}

void Sfx__ChangePitch(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &owned);
    float pitch = ts_PopFloat(ts, thread);
    if ((int)sound != -1) actor->sounds->ChangePitch(sound, pitch);
    if (owned && sound) delete[] sound;
}

void Sfx__IsPlaying(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* sound = ts_PopString(ts, thread, &owned);
    int playing = 0;
    if ((int)sound != -1) playing = actor->sounds->IsPlaying(sound);
    ts_PushInt(ts, thread, playing);
    if (owned && sound) delete[] sound;
}

void Voice__Play(ts_Actor* ts, int thread) {
    int owned;
    CActor* actor = ts->actorInfo.actor;
    char* name = ts_PopString(ts, thread, &owned);
    if ((int)name != -1) actor->sounds->PlayVoice(name);
    if (owned && name) delete[] name;
}

void Voice__Stop(ts_Actor* ts) { ts->actorInfo.actor->sounds->StopVoice(); }

void Voice__IsPlaying(ts_Actor* ts, int thread) {
    CActorSoundEmitter* sounds = ts->actorInfo.actor->sounds;
    ts_PushInt(ts, thread, sounds->IsVoicePlaying());
}

}
