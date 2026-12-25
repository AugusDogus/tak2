// Script natives of the woody bridge and the hanging bridge, the flies around Stink, the magic cage and the alchemy animals.
// After them functions that the compiler copied into the file: a matrix copy and parts of the avatar's states.
#define OWNS_8000B974
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/script.h"
#include "math/mtx.h"

// The enemies with the same iGroupID.
struct EnemyGroupMember {
    GP(CEnemy) enemy;
    char unk_4[0x14];
};
struct EnemyGroup {
    S32 id;
    Array<EnemyGroupMember> members;
};

// Variables of the scene code; the frame number is lbl_803D6A94.
struct SceneState {
    char unk_0[0x8C];
    S32 frame;                      // number of the frame that is drawn
};

extern "C" {
extern S32 lbl_80405F88;            // random seed
extern SceneState lbl_803D6A08;
extern Vec3f lbl_803BEC24[4];       // static table of HangingBridge__Advance
extern S32 lbl_80405B54;            // it is filled

extern char lbl_80345D08[];         // vtable of AvatarState
extern char lbl_8036E0E8[];         // vtable of AvatarRoamState
extern char lbl_8036D630[];         // vtable of AvatarRoamTrampoline
extern char lbl_80345CF0[];         // vtable of FunctorB<AvatarRoamState>

Vec3f GetBonePos(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
int SpawnParticles(const char* name, const Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillParticles(int emitter) asm("ParticleEmitter__Kill");
float SinOf(float) asm("sinf");
}

extern template struct FunctorB<AvatarRoamState>;

inline void* operator new(unsigned size, void* at) { return at; }

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

// Pins the first node of a rope to a point.
static inline void Hang(CRope* rope, const Vec3f& pos) { rope->chain.SetControlPos(0, pos); }

static inline void PushVec(ts_Actor* ts, int thread, const Vec3f& v)
{
    ts_PushFloat(ts, thread, v.x);
    ts_PushFloat(ts, thread, v.y);
    ts_PushFloat(ts, thread, v.z);
}

static inline bool WasDrawn(const CActor* actor) { return actor->ts->info->drawnFrame == lbl_803D6A08.frame; }
static inline void SetEither(bool& result, bool a, bool b) { result = a | b; }

extern "C" {
// Hangs two ropes on the bones ropeleft and roperight of the bridge. Arguments: the names of the left and the right rope.
// Pushes the positions of the right and the left bone, zeros for a rope that does not exist.
void WoodyBridge__AdjustRopes(ts_Actor* ts, int thread)
{
    int ownsLeft, ownsRight;
    char* leftName = ts_PopString(ts, thread, &ownsLeft);
    char* rightName = ts_PopString(ts, thread, &ownsRight);
    CActor* self = ts->actorInfo.actor;
    U8 bone;
    Vec3f right(0.0f, 0.0f, 0.0f);
    CRope* rope = (CRope*)CActorMgr__FindSimpleByName(rightName);
    if (rope) {
        CActor__GetBoneMatrix(self, "roperight", &bone);
        right = GetBonePos(self, bone);
        Hang(rope, right);
    }
    Vec3f left(0.0f, 0.0f, 0.0f);
    rope = (CRope*)CActorMgr__FindSimpleByName(leftName);
    if (rope) {
        CActor__GetBoneMatrix(self, "ropeleft", &bone);
        left = GetBonePos(self, bone);
        Hang(rope, left);
    }
    if (ownsLeft && leftName) delete[] leftName;
    if (ownsRight && rightName) delete[] rightName;
    PushVec(ts, thread, right);
    PushVec(ts, thread, left);
}

// Arguments: the names of the left and the right rope, the points for the right and the left one.
void WoodyBridge__SetRopes(ts_Actor* ts, int thread)
{
    int ownsLeft, ownsRight;
    char* leftName = ts_PopString(ts, thread, &ownsLeft);
    char* rightName = ts_PopString(ts, thread, &ownsRight);
    Vec3f right;
    Vec3f* r = &right;
    r->x = ts_PopFloat(ts, thread);
    r->y = ts_PopFloat(ts, thread);
    r->z = ts_PopFloat(ts, thread);
    Vec3f left;
    left.x = ts_PopFloat(ts, thread);
    left.y = ts_PopFloat(ts, thread);
    left.z = ts_PopFloat(ts, thread);
    CRope* rope = (CRope*)CActorMgr__FindSimpleByName(leftName);
    if (rope) Hang(rope, left);
    rope = (CRope*)CActorMgr__FindSimpleByName(rightName);
    if (rope) Hang(rope, right);
    if (ownsLeft && leftName) delete[] leftName;
    if (ownsRight && rightName) delete[] rightName;
}

// Turns the bridge up to 5 degrees to each side and moves the ends of four ropes to its corners. Arguments: the names of the ropes
// and the time; one swing takes 4 pi seconds.
void HangingBridge__Advance(ts_Actor* ts, int thread)
{
    int owned[4];
    char* names[4];
    names[0] = ts_PopString(ts, thread, &owned[0]);
    names[1] = ts_PopString(ts, thread, &owned[1]);
    names[2] = ts_PopString(ts, thread, &owned[2]);
    names[3] = ts_PopString(ts, thread, &owned[3]);
    float time = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    CSimple__SetAngleY((CSimple*)self, SinOf(time * 0.5f) * Rad(5.0f));
    int i;
    for (i = 0; i < 4; i++) {
        CRope* rope = (CRope*)CActorMgr__FindSimpleByName(names[i]);
        if (rope) {
            if (!lbl_80405B54) {
                lbl_80405B54 = 1;
                Vec3f* corner = lbl_803BEC24;
                corner->Set(1.8f, 0.0f, -1.0f);
                corner++;
                corner->Set(1.8f, 0.0f, 1.0f);
                corner++;
                corner->Set(-1.8f, 0.0f, -1.0f);
                corner++;
                corner->Set(-1.8f, 0.0f, 1.0f);
            }
            Vec3f pos = self->Pos() + lbl_803BEC24[i] * self->Rot();
            CRope__AttachTo(rope, &pos);
        }
    }
    for (i = 0; i < 4; i++) {
        if (owned[i] && names[i]) delete[] names[i];
    }
}

// Creates a fly at most 0.4 units beside the point 0.5 units above the actor. Pushes the particle and its offset from the actor.
void Stink__InitializeFly(ts_Actor* ts, int thread)
{
    CActor* self = ts->actorInfo.actor;
    Vec3f center = self->pos;
    Vec3f* c = &center;
    float range = 0.4f;
    float x = RANDOM(c->x - range, c->x + range);
    float y = RANDOM(c->y - range, c->y + range);
    float z = RANDOM(c->z - range, c->z + range);
    y += 0.5f;
    Vec3f pos(x, y, z);
    Vec3f vel;
    vel.x = RANDOM(-1.0f, 1.0f);
    vel.y = RANDOM(-1.0f, 1.0f);
    vel.z = RANDOM(-1.0f, 1.0f);
    int fly = Particle__SpawnOwned("StinkFly", &pos, &vel, 0, 0, 0, 0, 1.0f, 1.0f);
    x -= c->x;
    y -= c->y;
    z -= c->z;
    ts_PushInt(ts, thread, fly);
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, y);
    ts_PushFloat(ts, thread, z);
}

static inline Vec3f Moved(Vec3f p, float x, float y, float z) { return Vec3f(p.x + x, p.y + y, p.z + z); }

// Moves a fly with the actor. Arguments: the particle and its offset. It follows the height only by 5 to 30 percent.
void Stink__UpdateFly(ts_Actor* ts, int thread)
{
    int fly = ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    if (fly) {
        CActor* self = ts->actorInfo.actor;
        Vec3f old = Particle__GetOwnedWorldPosition(fly);
        Vec3f* o = &old;
        Vec3f pos = Moved(self->pos, x, y, z);
        float rise = pos.y - o->y;
        pos.y = rise * RANDOM(0.05f, 0.3f) + o->y;
        Particle__SetOwnedWorldPosition(fly, &pos);
    }
}

// Lets the effect Woody2Cage fly from the enemies of a group to the cage. When there is none and the time has come, it starts at the next
// enemy within 50 units, if the cage or one of the enemies was drawn in this frame. It flies 1 to 8 units per second, slower
// when it is near, and ends in the upper half of the cage; the next one starts a second later.
// Arguments: the emitter or 0, the time of the next start, the index of the next enemy, the id of the group. Pushes the first
// three again.
void Cage__AdvanceMagicEmitter(ts_Actor* ts, int thread)
{
    int emitter = ts_PopInt(ts, thread);
    float startTime = ts_PopFloat(ts, thread);
    int index = ts_PopInt(ts, thread);
    int groupId = ts_PopInt(ts, thread);
    CProtagonist* self = (CProtagonist*)(CActor*)ts->actorInfo.actor;
    if (!emitter) {
        if (gTime.prevTime > startTime) {
            bool drawn = WasDrawn(self);
            EnemyGroup* group = (EnemyGroup*)EnemyGroup__Find(groupId);
            if (group) {
                if (group->members.Count() > 0) {
                    for (int i = 0; !drawn && i < group->members.Count(); i++) {
                        bool before = drawn;
                        SetEither(drawn, before, WasDrawn(group->members.At(i).enemy));
                    }
                    if (drawn) {
                        if (index >= group->members.Count()) index = 0;
                        Vec3f* from = group->members.At(index).enemy->box.pos;
                        index++;
                        if (LenSq(self->pos - *from) <= 2500.0f)
                            emitter = SpawnParticles("Woody2Cage", from, 0, 0, 0, 0, 1, 0, -1);
                    }
                }
            }
        }
    }
    if (emitter) {
        Vec3f pos = Emitter__GetWorldPosition(emitter);
        Vec3f goal = *self->box.pos;
        goal.y += self->box.box.hi.y * 0.5f;
        float distance = (goal - pos).Length();
        if (distance > 2.0f) goal.y += distance * 0.6f;     // in an arc
        float speed = 8.0f;
        if (distance < 4.0f) {
            if (distance < 1.0f) speed = 1.0f;
            else speed = (distance - 1.0f) / 3.0f * 7.0f + 1.0f;
        }
        Vec3f vel = goal - pos;
        vel.Normalize();
        vel *= speed;
        pos += vel * gTime.dt;
        if (LenSq(goal - pos) < 0.25f * 0.25f) {
            KillParticles(emitter);
            emitter = 0;
            startTime = gTime.prevTime + 1.0f;
        } else {
            Emitter__SetWorldPosition(emitter, &pos);
        }
    }
    ts_PushInt(ts, thread, emitter);
    ts_PushFloat(ts, thread, startTime);
    ts_PushInt(ts, thread, index);
}

void AlchemyAnimal_IsThisMyModelName(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int same = strcmp(name, ((CSimple*)(CActor*)ts->actorInfo.actor)->modelName) == 0;
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, same);
}

// Gives the avatar an amount of item 15.
void AlchemyAnimal__GiveAlchemyAmount(ts_Actor* ts, int thread)
{
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    float amount = ts_PopFloat(ts, thread);
    if (avatar) AvatarInventory__AddItem(avatar->inventory, 15, 0, amount);
}

// The static constructors of the file: there are none.
void StaticInit__LevelScripts(int construct, unsigned priority) {}

Mtx44* Mtx44__Copy(Mtx44* d, const Mtx44* s)
{
    d->m[0][0] = s->m[0][0];
    d->m[0][1] = s->m[0][1];
    d->m[0][2] = s->m[0][2];
    d->m[0][3] = s->m[0][3];
    d->m[1][0] = s->m[1][0];
    d->m[1][1] = s->m[1][1];
    d->m[1][2] = s->m[1][2];
    d->m[1][3] = s->m[1][3];
    d->m[2][0] = s->m[2][0];
    d->m[2][1] = s->m[2][1];
    d->m[2][2] = s->m[2][2];
    d->m[2][3] = s->m[2][3];
    d->m[3][0] = s->m[3][0];
    d->m[3][1] = s->m[3][1];
    d->m[3][2] = s->m[3][2];
    d->m[3][3] = s->m[3][3];
    return d;
}

}

// The copy constructor of AvatarRoamTrampoline, which other natives call to read the state. The classes are written out here
// with their vtables: the real one gets a constructor made by the compiler.
struct StateCopy {
    GP(CAvatar) avatar;
    GP(char) vtable;
    StateCopy(const StateCopy& o) { vtable = lbl_80345D08; avatar = o.avatar; }
};
struct InputMapCopy {
    GP(Functor) handlers[sizeof(AvatarInputMap) / 4];
};
struct RoamStateCopy : StateCopy {
    InputMapCopy inputs;
    RoamStateCopy(const RoamStateCopy& o) : StateCopy(o) { vtable = lbl_8036E0E8; inputs = o.inputs; }
};
struct StickHandlerCopy {
    GP(char) vtable;
    GP(AvatarRoamState) owner;
    FunctorOf<AvatarRoamState>::Method fn;
    StickHandlerCopy(const StickHandlerCopy& o) { vtable = lbl_80345CF0; owner = o.owner; fn = o.fn; }
};
struct TrampolineCopy : RoamStateCopy {
    GP(AvatarModeRoam) mode;
    StickHandlerCopy on_F4;
    S32 moving;
    F32 stickSpeed;
    F32 unk_10C;
    F32 savedCameraDistance;
    GP(CActor) pad;
    S32 unk_118;
    S32 step;
    S32 unk_120;
    F32 timer;
    F32 fallSpeed;
    S32 unk_12C;
    TrampolineCopy(const TrampolineCopy& o)
        : RoamStateCopy(o), mode(o.mode), on_F4(o.on_F4), moving(o.moving), stickSpeed(o.stickSpeed), unk_10C(o.unk_10C)
    {
        vtable = lbl_8036D630;
        savedCameraDistance = o.savedCameraDistance;
        pad = o.pad;
        unk_118 = o.unk_118;
        step = o.step;
        unk_120 = o.unk_120;
        timer = o.timer;
        fallSpeed = o.fallSpeed;
        unk_12C = o.unk_12C;
    }
};
SIZE_CHECK(TrampolineCopy, 0x130);

extern "C" TrampolineCopy* AvatarRoamTrampoline__CopyConstruct(TrampolineCopy* self, const TrampolineCopy* other)
{
    return new (self) TrampolineCopy(*other);
}

void AvatarState::Begin() {}
void AvatarState::Step(F32 dt) {}

template <> void FunctorB<AvatarRoamState>::Call() { (owner->*fn)(); }

extern "C" void GlobalCtor__LevelScripts() { StaticInit__LevelScripts(1, 0xFFFF); }
