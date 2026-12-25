// Script natives of every actor: position, animation, light, visibility, particle effects, bones, removal and swooshes.
#define OWNS_801D5974
#include "game/functions.h"
#include "math/geom.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/query.h"
#include "game/script.h"

extern "C" {
CActor* ts_PopActor(ts_Actor* ts, int thread, int maybeNull);

extern S32 lbl_80405F88;                // random seed

int SpawnParticles(const char* name, const Vec3f* pos, const Vec3f* dir, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");
int CreateEmitter(const char* name, const Vec3f* pos, const Vec3f* vel, const Vec3f* aim, int active, int axis, int fixed, int, int)
    asm("ParticleEmitter__Create");
int ActivateEmitter(int emitter) asm("Emitter__Activate");
int DeactivateEmitter(int emitter) asm("Emitter__Deactivate");
int KillEmitter(int emitter) asm("ParticleEmitter__Kill");
int KillParticle(int particle, int keepCallback) asm("Particle__KillOwned");
int SetEmitterVelocity(int emitter, const Vec3f* vel) asm("Emitter__SetEjectVelocity");
int FindBone(Skeleton* skeleton, GP(Bone)* bone, const char* name) asm("Skeleton__FindBoneByName");
int CreateSwoosh(CActor* actor, int bone, S32* color, float alpha, float life, float density, float range, float insetStart,
    float insetEnd, int additive) asm("SwooshStreak__CreateOnBone");
int CreateSwooshOnBone(const char* name, CActor* actor, int bone, float insetStart, float insetEnd, float density) asm("SwooshStreak__CreateByNameOnBone");
int CreateSwooshBetween(const char* name, const Vec3f* from, const Vec3f* to, float density) asm("SwooshStreak__CreateByName");
int KillSwoosh(int swoosh) asm("SwooshStreak__Free");
}

static inline CActor* Self(ts_Actor* ts) { return ts->actorInfo.actor; }

// Starts a particle effect once. dir may be 0.
#define SPAWN_EFFECT(name, pos, dir) SpawnParticles(name, pos, dir, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)

// Frees a string from ts_PopString.
static inline void FreeString(char* s, int owned) { if (owned && s) Heap_DeleteArray(s); }

// The last component is on top of the stack.
static inline void PopVector(ts_Actor* ts, int thread, Vec3f& v)
{
    v.z = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.x = ts_PopFloat(ts, thread);
}

// Ready to be removed by the manager.
static inline int IsDying(CActor* actor)
{
    int dying = 0;
    if (actor->dying != 0 && actor->holdCount <= 0) dying = 1;
    return dying;
}

extern "C" {
// Pushes the actor of the script.
void Actor__GetPointer(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)Self(ts)); }

// Pushes the address of a variable of the script.
void Actor__GetVarPointer(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, Script__GetVariableAddress(ts, thread, name));
    FreeString(name, owned);
}

// Pushes the position of an actor and its squared distance from the script's own actor.
void Actor__GetPosition(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    Vec3f own;
    own = ts->mtx.Pos();
    Vec3f& pos = actor->pos;
    Vec3f d = own - pos;
    float distSq = LenSq(d);
    ts_PushFloat(ts, thread, pos.x);
    ts_PushFloat(ts, thread, pos.y);
    ts_PushFloat(ts, thread, pos.z);
    ts_PushFloat(ts, thread, distSq);
}

// Pushes the position of an actor, 0 0 0 if there is none.
void Actor__GetPositionNoDist(ts_Actor* ts, int thread)
{
    Vec3f pos;
    ZeroVec(pos);
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (actor) pos = actor->pos;
    ts_PushFloat(ts, thread, X(pos));
    ts_PushFloat(ts, thread, Y(pos));
    ts_PushFloat(ts, thread, Z(pos));
}

// Loads a motion file and an animation script, which starts at a label (0xFFFF for none). The directory may be empty.
void Actor__LoadMotion(ts_Actor* ts, int thread)
{
    char oldPath[0x100];
    int scriptOwned;
    int motionOwned;
    int directoryOwned;
    int label = ts_PopInt(ts, thread);
    char* script = ts_PopString(ts, thread, &scriptOwned);
    char* motion = ts_PopString(ts, thread, &motionOwned);
    char* directory = ts_PopString(ts, thread, &directoryOwned);
    CActor* actor = Self(ts);
    strcpy(oldPath, gDataPath.path);
    LoadContext__SetBasePath(&gDataPath, "");
    if (directory && strlen(directory)) CActor__LoadMotionFrom(actor, directory, motion, script, label & 0xFFFF, 0, 0xFFFF);
    else CActor__LoadMotion((char*)actor, motion, script, label & 0xFFFF, 0, 0xFFFF);
    LoadContext__SetBasePath(&gDataPath, oldPath);
    if (scriptOwned) free(script);
    if (motionOwned) free(motion);
    if (directoryOwned) free(directory);
}

// Loads an animation script into one of the threads and starts it at a label, 0xFFFF for none.
void Actor__LoadAnimScript(ts_Actor* ts, int thread)
{
    int owned;
    int target = ts_PopInt(ts, thread);
    int label = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    AnimScript__LoadThread(ts, target, name, 0x26, 1);
    if (label != 0xFFFF) {
        ts_StartScript(ts, target, label & 0xFFFF, 1);
        ts_Advance(ts, target, 1);
    }
    if (owned) free(name);
}

void Actor__SetAnimationRate(ts_Actor* ts, int thread)
{
    CActor* actor = Self(ts);
    float rate = ts_PopFloat(ts, thread);
    AnimPlayer__SetRate((char*)&actor->ts->players[0], rate);
}

// Weight of the animation of one player.
void Actor__SetBlendRatio(ts_Actor* ts, int thread)
{
    int player = ts_PopInt(ts, thread);
    float ratio = ts_PopFloat(ts, thread);
    AnimPlayer__SetBlend((char*)&Self(ts)->ts->players[player], ratio);
}

// Starts a label unless its entry point runs already.
int Actor__StartAnimation(ts_Actor* ts, int thread)
{
    int label = ts_PopInt(ts, thread) & 0xFFFF;
    return CActor__StartAnimation(Self(ts), label, 0, 0, 0);
}

// Starts a label on one of the animation threads, also if it runs already, and runs the thread for one tick.
int Actor__StartSecondaryAnimation(ts_Actor* ts, int thread)
{
    int target = ts_PopInt(ts, thread);
    int label = ts_PopInt(ts, thread);
    return CActor__StartAnimation(Self(ts), label & 0xFFFF, 1, 1, target);
}

// Starts a label, also if it runs already.
int Actor__ForceAnimation(ts_Actor* ts, int thread)
{
    int label = ts_PopInt(ts, thread) & 0xFFFF;
    return CActor__StartAnimation(Self(ts), label, 1, 0, 0);
}

// The same without the tick.
int Actor__ForceSecondaryAnimation(ts_Actor* ts, int thread)
{
    int target = ts_PopInt(ts, thread);
    int label = ts_PopInt(ts, thread);
    return CActor__StartAnimation(Self(ts), label & 0xFFFF, 1, 0, target);
}

// Sets ActorLight::source; a number that is not known gives 0.
void Actor__SetLightColorSource(ts_Actor* ts, int thread)
{
    int source = ts_PopInt(ts, thread);
    switch (source) {
    case 1: source = 1; break;
    case 2: source = 2; break;
    case 3: source = 3; break;
    case 0:
    default: source = 0; break;
    }
    CActor__SetLightSource(Self(ts), source);
}

void Actor__OtherSetLightColorSource(ts_Actor* ts, int thread)
{
    int source = ts_PopInt(ts, thread);
    CActor* actor = ts_PopActor(ts, thread, 0);
    switch (source) {
    case 1: source = 1; break;
    case 2: source = 2; break;
    case 3: source = 3; break;
    case 0:
    default: source = 0; break;
    }
    CActor__SetLightSource(actor, source);
}

// Lower limit of the brightness.
void Actor__SetLightColorFloor(ts_Actor* ts, int thread)
{
    float floor = ts_PopFloat(ts, thread);
    Self(ts)->light.floor = floor;
}

// Uses the ambient light of the scene.
void Actor__SetBaseAmbientLight(ts_Actor* ts, int thread)
{
    CActor* actor = Self(ts);
    actor->light.baseAmbient = SceneLights__GetAmbientColor();
}

void Actor__SetLightColor(ts_Actor* ts, int thread)
{
    Vec3f color;
    color.z = ts_PopFloat(ts, thread);
    color.y = ts_PopFloat(ts, thread);
    color.x = ts_PopFloat(ts, thread);
    CActor__SetLightColor((char*)Self(ts), &color);
}

void Actor__Hide(ts_Actor* ts, int thread)
{
    int hide = ts_PopInt(ts, thread) != 0;
    ts_PopActor(ts, thread, 0)->Actor_v11(hide);
}

void Actor__IsHidden(ts_Actor* ts, int thread)
{
    ts_PushInt(ts, thread, Self(ts)->ts->flags & kInstanceHidden);
}

void Actor__IsHiddenActor(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, actor->ts->flags & kInstanceHidden);
}

void Actor__ToProtagonistCast(ts_Actor* ts, int thread) { CProtagonist__EnableCollision(ts_PopActor(ts, thread, 0)); }

void Actor__ToNonProtagonistCast(ts_Actor* ts, int thread) { CProtagonist__DisableCollision(ts_PopActor(ts, thread, 0)); }

// Pushes the height of the ground below a point, -3.39e38 if there is none.
void Actor__FindGroundXYZ(ts_Actor* ts, int thread)
{
    float z = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float x = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    if (Self(ts)) {
        CQueryXZ query;
        query.includeMask = kLayerC0000000;
        query.Above(pos, 0.01f);
        if (CastQuery(&query)) SetY(pos, query.end.y);
        else SetY(pos, -3.39e38f);
    }
    ts_PushFloat(ts, thread, Y(pos));
}

// Starts an effect at a point in the space of the actor. The direction is in that space too, 0 0 0 for none.
void Actor__ParticleEffectPos(ts_Actor* ts, int thread)
{
    Vec3f pos, dir;
    PopVector(ts, thread, dir);
    PopVector(ts, thread, pos);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    pos = pos * actor->rot;
    pos += actor->pos;
    dir = dir * actor->rot;
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) SPAWN_EFFECT(name, &pos, 0);
    else SPAWN_EFFECT(name, &pos, &dir);
    FreeString(name, owned);
}

// The same with the point and the direction in the world.
void Actor__ParticleEffectWorldPos(ts_Actor* ts, int thread)
{
    Vec3f pos, dir;
    PopVector(ts, thread, dir);
    PopVector(ts, thread, pos);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) SPAWN_EFFECT(name, &pos, 0);
    else SPAWN_EFFECT(name, &pos, &dir);
    FreeString(name, owned);
}

// Starts an effect at the position of the actor.
void Actor__ParticleEffect(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    SPAWN_EFFECT(name, &Self(ts)->pos, 0);
    FreeString(name, owned);
}

// The same in the direction in which the actor moves.
void Actor__ParticleEffectVel(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    Vec3f dir = actor->vel;
    if (Normalize(dir)) SPAWN_EFFECT(name, &actor->pos, &dir);
    else SPAWN_EFFECT(name, &actor->pos, 0);
    FreeString(name, owned);
}

// Starts an effect at a random point in the middle half of the bounding box of the actor.
void Actor__RandomParticleEffect(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    Vec3f pos = (actor->ts->box.hi + actor->ts->box.lo) * 0.5f;
    Vec3f range = (actor->ts->box.hi - actor->ts->box.lo) * 0.25f;
    Vec3f& p = pos;
    float x = RandRange(&lbl_80405F88, -range.x, range.x);
    float y = RandRange(&lbl_80405F88, -range.y, range.y);
    float z = RandRange(&lbl_80405F88, -range.z, range.z);
    p += Vec3f(x, y, z);
    SPAWN_EFFECT(name, &p, 0);
    FreeString(name, owned);
}

// Creates an emitter at a point in the space of the actor and pushes its id. The velocity is not turned with the actor.
void Actor__ParticleEmitterPos(ts_Actor* ts, int thread)
{
    Vec3f pos, vel;
    PopVector(ts, thread, vel);
    PopVector(ts, thread, pos);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    pos = pos * actor->rot;
    pos += actor->pos;
    int emitter = CreateEmitter(name, &pos, &vel, 0, 0, 0, 1, 0, -1);
    ts_PushInt(ts, thread, emitter);
    FreeString(name, owned);
}

// The same with a point in the world.
void Actor__ParticleEmitterWorldPos(ts_Actor* ts, int thread)
{
    Vec3f pos, vel;
    PopVector(ts, thread, vel);
    PopVector(ts, thread, pos);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int emitter = CreateEmitter(name, &pos, &vel, 0, 0, 0, 1, 0, -1);
    ts_PushInt(ts, thread, emitter);
    FreeString(name, owned);
}

// Creates an emitter from the full list of arguments. The three vectors are addresses (Actor__GetVarPointer).
void Actor__ParticleEmitter(ts_Actor* ts, int thread)
{
    int owned;
    int fixed = ts_PopInt(ts, thread) != 0;
    int axis = ts_PopInt(ts, thread);
    int active = ts_PopInt(ts, thread) != 0;
    Vec3f* aim = (Vec3f*)ts_PopInt(ts, thread);
    Vec3f* vel = (Vec3f*)ts_PopInt(ts, thread);
    Vec3f* pos = (Vec3f*)ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    int emitter = CreateEmitter(name, pos, vel, aim, active, axis, fixed, 0, -1);
    ts_PushInt(ts, thread, emitter);
    FreeString(name, owned);
}

// Here and in the next function x is on top of the stack, not z.
int Actor__SetParticleEmitterWorldPos(ts_Actor* ts, int thread)
{
    int emitter = ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    return Emitter__SetWorldPosition(emitter, &pos);
}

int Actor__SetParticleEmitterEjectVel(ts_Actor* ts, int thread)
{
    int emitter = ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Vec3f vel(x, y, z);
    return SetEmitterVelocity(emitter, &vel);
}

// Creates an emitter that follows the position and the velocity of the actor.
void Actor__ParticleEmitterMov(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    int emitter = CreateEmitter(name, &actor->pos, &actor->vel, 0, 0, 0, 0, 0, -1);
    ts_PushInt(ts, thread, emitter);
    FreeString(name, owned);
}

void Actor__ActivateParticleEmitter(ts_Actor* ts, int thread)
{
    int activate = ts_PopInt(ts, thread) != 0;
    int emitter = ts_PopInt(ts, thread);
    if (emitter) {
        if (activate) ActivateEmitter(emitter);
        else DeactivateEmitter(emitter);
    }
}

void Actor__KillOwnedParticle(ts_Actor* ts, int thread)
{
    int particle = ts_PopInt(ts, thread);
    if (particle) KillParticle(particle, 0);
}

void Actor__KillParticleEmitter(ts_Actor* ts, int thread)
{
    int emitter = ts_PopInt(ts, thread);
    if (emitter) KillEmitter(emitter);
}

void Actor__SetBoneScale(ts_Actor* ts, int thread)
{
    int owned;
    GP(Bone) bone;
    float scale = ts_PopFloat(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    FindBone(actor->ts->skeleton, &bone, name);
    Bone__SetScale(bone, scale);
    FreeString(name, owned);
}

void Actor__ShowBone(ts_Actor* ts, int thread)
{
    int owned;
    U8 bone;
    int show = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    CActor__GetBoneMatrix(actor, name, &bone);
    CActor__ShowBone((char*)actor, bone, show == 1);
    FreeString(name, owned);
}

void Actor__ShowBoneForActor(ts_Actor* ts, int thread)
{
    int owned;
    U8 bone;
    int show = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    CActor__GetBoneMatrix(actor, name, &bone);
    CActor__ShowBone((char*)actor, bone, show == 1);
    FreeString(name, owned);
}

void Actor__MarkActorForDeath(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (actor && !IsDying(actor)) CActor__MarkForDeath(actor, 0.0f);
}

// Removes an actor after a delay in seconds. If it is dying already, mode 0 only shortens the delay and mode 1 replaces it.
void Actor__MarkActorForDeathDelay(ts_Actor* ts, int thread)
{
    int mode = ts_PopInt(ts, thread);
    float delay = ts_PopFloat(ts, thread);
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (actor) {
        if (!IsDying(actor)) {
            CActor__MarkForDeath(actor, delay);
        } else if (mode == 0) {
            if (delay < actor->deathDelay) actor->deathDelay = delay;
        } else if (mode == 1) {
            actor->deathDelay = delay;
        }
    }
}

// Adds event groups that are told when an actor is removed.
void Actor__RegisterActorToSendDeathEvent(ts_Actor* ts, int thread)
{
    int groups = ts_PopInt(ts, thread);
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->deathEvents |= groups;
}

// Adds collision layers.
void Actor__SetActorCategory(ts_Actor* ts, int thread)
{
    int layers = ts_PopInt(ts, thread);
    Self(ts)->category.v |= layers;
}

void Actor__ClearActorCategory(ts_Actor* ts, int thread)
{
    int layers = ts_PopInt(ts, thread);
    Self(ts)->category.v &= ~layers;
}

// Creates a swoosh behind a bone without a definition from the particle library and pushes its id.
void Actor__CreateSwoosh(ts_Actor* ts, int thread)
{
    int owned;
    U8 bone;
    int additive = 1;
    float insetEnd = ts_PopFloat(ts, thread);
    float insetStart = ts_PopFloat(ts, thread);
    float range = ts_PopFloat(ts, thread);
    float density = ts_PopFloat(ts, thread);
    if (ts_PopInt(ts, thread) == 0) additive = 0;
    float life = ts_PopFloat(ts, thread);
    float alpha = ts_PopFloat(ts, thread);
    S32 color = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    CActor__GetBoneMatrix(actor, name, &bone);
    int swoosh = CreateSwoosh(actor, bone, &color, alpha, life, density, range, insetStart, insetEnd, additive);
    ts_PushInt(ts, thread, swoosh);
    FreeString(name, owned);
}

// Creates a swoosh of the particle library behind the middle part of a bone (portion 1 for all of it) and pushes its id.
// Without such a bone it is between the corners of the bounding box. Both names are freed by the flag of the second one.
void Actor__CreateSwooshFromRecord(ts_Actor* ts, int thread)
{
    int owned;
    float portion = ts_PopFloat(ts, thread);
    float density = ts_PopFloat(ts, thread);
    char* record = ts_PopString(ts, thread, &owned);
    char* boneName = ts_PopString(ts, thread, &owned);
    CActor* actor = Self(ts);
    GP(Bone) bone;
    int swoosh;
    FindBone(actor->ts->skeleton, &bone, boneName);
    if (bone) {
        float half = portion * 0.5f;
        swoosh = CreateSwooshOnBone(record, actor, bone->b.id, 0.5f - half, half + 0.5f, density);
    } else {
        swoosh = CreateSwooshBetween(record, &actor->ts->box.hi, &actor->ts->box.lo, density);
    }
    ts_PushInt(ts, thread, swoosh);
    if (owned) {
        if (record) Heap_DeleteArray(record);
        if (boneName) Heap_DeleteArray(boneName);
    }
}

void Actor__ActivateSwoosh(ts_Actor* ts, int thread) { SwooshStreak__Start(ts_PopInt(ts, thread)); }

// Switches a swoosh off: at once, or it only stops growing and the points that it has fade away.
void Actor__DeactivateSwoosh(ts_Actor* ts, int thread)
{
    int atOnce = ts_PopInt(ts, thread) != 0;
    SwooshStreak__Stop(ts_PopInt(ts, thread), atOnce);
}

void Actor__KillSwoosh(ts_Actor* ts, int thread) { KillSwoosh(ts_PopInt(ts, thread)); }

// Makes a swoosh as transparent as the actor.
void Actor__ControlSwooshConstantAlpha(ts_Actor* ts, int thread)
{
    int swoosh = ts_PopInt(ts, thread);
    SwooshStreak__SetOpacityPtr(swoosh, (char*)&Self(ts)->ts->alpha);
}

// Sets kSwooshVertical.
void Actor__SwooshBoneVertical(ts_Actor* ts, int thread)
{
    int vertical = ts_PopInt(ts, thread) != 0;
    SwooshStreak__SetVertical(ts_PopInt(ts, thread), vertical);
}

// Pushes 1 if the actor stands on a surface with this name.
void Actor__IsOnSurfaceType(ts_Actor* ts, int thread)
{
    int owned;
    int result = 0;
    char* name = ts_PopString(ts, thread, &owned);
    char* surface = CMover__GetGroundSurfaceName(Self(ts));
    if (surface) result = strcmp(surface, name) == 0;
    ts_PushInt(ts, thread, result);
    if (owned) Heap_Delete(name);
}
}
