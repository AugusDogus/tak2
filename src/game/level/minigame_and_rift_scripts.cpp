// Script natives of single mini games (dart plates, balloon heads, boards), of the bees, and of the rift and dream effects.
#define OWNS_80020250
#include "game/functions.h"
#include "game/actor.h"
#include "game/avatar.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/script.h"
#include "game/world.h"

// Wave that shifts the rings of a distortion along its axis.
struct DistortionWave {
    enum Kind { kNone = 0, kSine = 1, kCosine = 2, kNoise = 3, kTable = 4, kSmoothTable = 5 };

    S32 kind;
    F32 frequency;
    F32 amplitude;
    GP(F32) table;                  // for the last two kinds
    F32 tableMax;

    DistortionWave(int kind, float frequency, float amplitude) {
        table = 0;
        DistortionWave__Init(this, kind, frequency, amplitude);
    }
};
SIZE_CHECK(DistortionWave, 0x14);

static inline void SetHeadScale(CAvatar* avatar, float scale) {
    avatar->headScale = scale;
    avatar->headScaleRest = scale;
    avatar->headScaleSpeed = 0.0f;
}

extern "C" {
extern const int lbl_80390B34[10][12];              // orders of the dart groups 1 to 6, each group twice
int SpawnParticles(const char* name, const Vec3f* pos, const Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
// Distorts the picture behind a disc of rings around pos; the axis is dir. The colours are those at the centre, at
// keyRadius and at the edge. The disc grows for attack seconds, stays for hold and shrinks for decay.
int SpawnDistortion(const Vec3f* pos, const Vec3f* dir, int sides, int rings, float scaleY, float keyRadius, float radius,
                    float attack, float hold, float decay, float phaseScale, int randomPhase, float twist, DistortionWave* wave,
                    const Vec4f* color0, const Vec4f* color1, const Vec4f* color2, float twistPeriod, float twistPhase,
                    int looping, float spin, float pull) asm("Distort__Create");

void DinkyDart__EnablePlate(ts_Actor* ts, int thread) {
    CTriggerBox* plate = (CTriggerBox*)ts_PopActor(ts, thread, 0);
    Vec3f pos;
    Vec3f vel;
    Vec3f* p = &pos;
    Vec3f* from = &plate->CActor::pos;
    Vec3f* v = &vel;
    p->x = from->x; p->y = from->y; p->z = from->z;
    { float zero = 0.0f; v->z = zero; v->y = zero; v->x = zero; }
    SpawnParticles("PPAppear", p, v, 0, 0, 0, 1, 0, -1);
    plate->enabled = 1;
    CSimple__UpdateCollisionMask(plate);
    plate->Actor_v11(0);
    CSimple__HideShadow(plate, 0);
    CProtagonist__EnableCollision(plate);
}

void DinkyDart__DisablePlate(ts_Actor* ts, int thread) {
    CTriggerBox* plate = (CTriggerBox*)ts_PopActor(ts, thread, 0);
    plate->enabled = 0;
    CSimple__UpdateCollisionMask(plate);
    plate->Actor_v11(1);
    CSimple__HideShadow(plate, 1);
    CProtagonist__DisableCollision(plate);
}

// Pushes the number in the tenth and eleventh character of the actor's name.
void DinkyDart__GetGroupFromName(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    const signed char* name = (const signed char*)actor->ts->info->name;
    ts_PushInt(ts, thread, (name[9] - '0') * 10 + name[10] - '0');
}

// Pushes a group from the table of orders; the arguments are the place in the order, from 1, and the order.
void DinkyDart__SetupGroup(ts_Actor* ts, int thread) {
    int place = ts_PopInt(ts, thread);
    int order = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, lbl_80390B34[order][place - 1]);
}

void DinkyHead__ResetAvatarHeadSize(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    SetHeadScale(avatar, 1.0f);
    Bone* head = (Bone*)CActor__GetBoneByName(avatar, "head");
    if (head) Bone__SetScale(head, avatar->headScale);
}

void DinkyBoardingGames__ResetBoard(ts_Actor* ts, int thread) {
    AvatarBoardState* board = &((CAvatar*)ts_PopActor(ts, thread, 0))->boardMode.board;
    AvatarBoardState__Reset(board);
    AvatarBoardState__Begin(board);
}
}

static inline Vec3f operator/(const Vec3f& v, float s) {
    float inv = 1.0f / s;
    return Vec3f(v.x * inv, v.y * inv, v.z * inv);
}

extern "C" {
// Pushes the middle of the last link of the first bone chain.
void Beehive__GetBonePos(ts_Actor* ts, int thread) {
    BoneChain* chain = ts->actorInfo.actor->chains->first;
    int count = chain->count;
    int last = count - 1;
    int previous = count - 2;
    Vec3f end = chain->Pos(last);
    Vec3f start = chain->Pos(previous);
    Vec3f middle = (end + start) / 2.0f;
    ts_PushFloat(ts, thread, middle.x);
    ts_PushFloat(ts, thread, middle.y);
    ts_PushFloat(ts, thread, middle.z);
}

// One frame of a circling swarm. Arguments: centre, angle, radius, target, whether it turns backwards.
// The centre moves by 0.1 towards the target, the radius shrinks to 0.5. Pushes the new centre, angle and radius.
void Beeswarm__UpdateOrbit(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    float radius = ts_PopFloat(ts, thread);
    float targetX = ts_PopFloat(ts, thread);
    float targetY = ts_PopFloat(ts, thread);
    float targetZ = ts_PopFloat(ts, thread);
    int backwards = ts_PopInt(ts, thread);
    Vec3f d(targetX - x, targetY - y, targetZ - z);
    if (LenSq(d) < 0.1f * 0.1f) {
        x = targetX;
        y = targetY;
        z = targetZ;
    } else {
        NormFast(d);
        Vec3f step = d;
        step *= 0.1f;
        x += step.x;
        y += step.y;
        z += step.z;
    }
    float newAngle;
    if (backwards == 0) newAngle = angle + gTime.dt * 3.1415925f;
    else newAngle = angle - gTime.dt * 3.1415925f;
    if (radius > 0.5f) radius -= 0.05f;
    else radius = 0.5f;
    self->pos.Set(sinf(newAngle) * radius + x, y, cosf(newAngle) * radius + z);
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, y);
    ts_PushFloat(ts, thread, z);
    ts_PushFloat(ts, thread, newAngle);
    ts_PushFloat(ts, thread, radius);
}

// The arguments of the rift effects are a position and the direction of the axis.
void Rift__SpawnEffect(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float dirX = ts_PopFloat(ts, thread);
    float dirY = ts_PopFloat(ts, thread);
    float dirZ = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    Vec3f dir(dirX, dirY, dirZ);
    Vec4f color0(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f color1(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f color2(1.0f, 1.0f, 1.0f, 0.0f);
    SpawnDistortion(&pos, &dir, 10, 15, 1.8f, 1.0f, 1.6f, 0.4f, 3.0f, 2.0f, 10.0f, 0, 0.025f,
                    new DistortionWave(DistortionWave::kSine, -10.0f, 0.05f), &color0, &color1, &color2, 0.125f, 0.0f, 0, 0.0f, 0.0f);
}

// Does nothing in the Moon Juju interlude.
void Rift__OpenCloseEffect(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float dirX = ts_PopFloat(ts, thread);
    float dirY = ts_PopFloat(ts, thread);
    float dirZ = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    Vec3f dir(dirX, dirY, dirZ);
    int show = 1;
    if (gWorld->setup->level == LEVEL_ST2MJINT) show = 0;
    if (show) {
        Vec4f color0(1.0f, 1.0f, 1.0f, 1.0f);
        Vec4f color1(1.0f, 1.0f, 1.0f, 1.0f);
        Vec4f color2(1.0f, 1.0f, 1.0f, 0.0f);
        SpawnDistortion(&pos, &dir, 10, 15, 1.8f, 1.0f, 1.6f, 0.1f, 0.0f, 2.0f, 10.0f, 0, 0.05f,
                        new DistortionWave(DistortionWave::kSine, -10.0f, 0.1f), &color0, &color1, &color2, 0.125f, 0.0f, 0, 0.0f, 0.0f);
    }
}

// Creates a lasting distortion of the size of the actor's box, with a swirl of particles, and pushes it.
// DreamCollapse__Move puts it in its place.
void DreamCollapse__Create(ts_Actor* ts, int thread) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f dir(0.0f, 0.0f, 1.0f);
    CProtagonist* self = (CProtagonist*)ts_GetActor(ts);
    Vec3f& lo = self->box.box.lo;
    Vec3f& hi = self->box.box.hi;
    float width = hi.x - lo.x;
    float scaleY = (hi.y - lo.y) / width;
    float depth = hi.z - lo.z;
    float radius = width * 0.5f;
    Vec4f color0(0.0f, 0.0f, 0.0f, 1.0f);
    Vec4f color1(0.95f, 0.95f, 0.95f, 1.0f);
    Vec4f color2(1.0f, 1.0f, 1.0f, 0.0f);
    DistortionWave* wave = new DistortionWave(DistortionWave::kSine, -10.0f, 0.1f);
    int distortion = SpawnDistortion(&pos, &dir, 20, 30, scaleY, radius * 0.99f, radius, 0.0f, 0.0f, 0.0f, 5.0f, 0, 0.1f,
                                     wave, &color0, &color1, &color2, 1.0f, 0.0f, 1, 0.75f, depth);
    SpawnParticles("VortexSwirl", &self->pos, 0, 0, 0, 0, 0, 0, -1);
    ts_PushInt(ts, thread, distortion);
}

void DreamCollapse__Move(ts_Actor* ts, int thread) {
    WorldSpaceDistortion* distortion = (WorldSpaceDistortion*)ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float dirX = ts_PopFloat(ts, thread);
    float dirY = ts_PopFloat(ts, thread);
    float dirZ = ts_PopFloat(ts, thread);
    Vec3f pos(x, y, z);
    Vec3f dir(dirX, dirY, dirZ);
    Distort__SetEffectTransform(distortion, &pos, &dir);
}

void RiftBreakEffect(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float dirX = ts_PopFloat(ts, thread);
    float dirY = ts_PopFloat(ts, thread);
    float dirZ = ts_PopFloat(ts, thread);
    Vec4f color0(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f color1(1.0f, 1.0f, 1.0f, 1.0f);
    Vec4f color2(1.0f, 1.0f, 1.0f, 0.0f);
    Vec3f pos(x, y, z);
    Vec3f dir(dirX, dirY, dirZ);
    Vec3f* p = &pos;
    Vec3f* d = &dir;
    DistortionWave* wave = new DistortionWave(DistortionWave::kSine, -10.0f, 0.2f);
    SpawnDistortion(p, d, 10, 15, 1.8f, 1.6f, 2.6f, 0.0f, 0.0f, 4.0f, 8.0f, 0, 0.0f,
                    wave, &color0, &color1, &color2, 0.0f, 0.0f, 0, 0.0f, 0.0f);
}
}
