// Hanging on a ledge: the constructors of the mode and its state, and the state that moves the avatar with the actor it hangs on.
#define OWNS_80123F04
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/simple.h"
#include "math/geom.h"

extern template struct FunctorA<AvatarLedgeState>;
extern template struct FunctorB<AvatarLedgeState>;

extern "C" {
extern const S32 lbl_80407084;                      // 0: the contact is ignored
}

// AvatarLedgeState::flags
enum LedgeFlags {
    LEDGE_ATTACHED = 0x1,
    LEDGE_FALLING = 0x2                             // set by the event LedgeGravity
};

enum { INPUT_CLIMB_UP = 4 };                        // a row of AvatarInputMap::handlers

static inline Vec3f& Position(CActor* actor) { return actor->pos; }
static inline Vec3f& Velocity(CActor* actor) { return actor->vel; }

AvatarModeLedge::AvatarModeLedge(CAvatar* avatar) : AvatarMode(avatar), hang(avatar, this) {}

AvatarLedgeState::AvatarLedgeState(CAvatar* avatar, AvatarModeLedge* mode)
    : AvatarState(avatar),
      on_13C(this, &AvatarLedgeState::On_8012590C),
      on_14C(this, &AvatarLedgeState::On_80125B1C),
      on_15C(this, &AvatarLedgeState::On_80125BB4),
      on_16C(this, &AvatarLedgeState::On_80125BB8)
{
    this->mode = mode;
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_LedgeGravity, "LedgeGravity", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_SetLedgeCriteriaGround, "SetLedgeCriteriaGround", this, 0);
}

int AvatarLedgeState::AvatarLedgeState_v28() {}

void AvatarLedgeState::Init()
{
    int none = 0;
    flags = none;
    AvatarLedgeState_v29();
    AvatarInputMap* map = &inputs;
    map->stick = &on_13C;
    map->handlers[INPUT_CLIMB_UP][0] = &on_14C;
    base = (CActor*)none;
    unk_C = none;
    unk_14 = CSurfaceTable__FindType(gSurfaces, "NoLedgeHang", -1);
    unk_18 = CSurfaceTable__FindType(gSurfaces, "LedgeHang", -1);
}

void AvatarLedgeState::AvatarLedgeState_v29() {}
void AvatarLedgeState::AvatarLedgeState_v30() {}
void AvatarLedgeState::TuningChanged() {}
void AvatarLedgeState::Think() { OFF(S32, this, 0x8) = 0; }      // set when it takes hold
void AvatarLedgeState::BeginStep(F32 dt) {}

// Moves with the actor that the ledge belongs to: the avatar is turned around it with its angular velocity and gets the velocity
// of its place there. After the event LedgeGravity it falls with 2 percent damping of the horizontal velocity, until there is
// ground less than 0.1 units below the feet.
void AvatarLedgeState::Step(F32 dt)
{
    Vec3f spin, offset, turned, moved, v;
    Mat33 turn;
    if (!(Abs(dt) < 0.0000001f) && base) {
        spin = base->angVel;
        turn.SetEuler(spin * dt);
        offset = avatar->CActor::pos - base->Pos();
        turned = offset * turn;
        moved = turned - offset;
        v = base->vel;
        avatar->vel = moved * (1.0f / dt) + v;
        avatar->CActor::pos += avatar->vel * dt;
        Vec3f angles;
        angles.x = 0.0f;
        angles.y = 0.0f;
        angles.z = 0.0f;
        avatar->yaw += spin.Ref().y * dt;
        angles.y = avatar->yaw;
        avatar->rot.SetEuler(angles);
    } else {
        ZeroVec(avatar->vel);
    }
    if (flags & LEDGE_FALLING) {
        CQueryLine query;
        RayHit hit;
        Vec3f from, to;
        to = avatar->CActor::pos;
        from = to;
        from.y += 0.25f;
        to.y -= 0.1f;
        query.Ignore(avatar);
        query.GetRay().SetSegment(from, to);
        if (!hit.Fill(query.GetRay(), CastQuery(&query))) {
            avatar->CActor::pos.x += avatar->vel.x * dt;
            Position(avatar).z += avatar->vel.z * dt;
            avatar->vel.x *= 0.98f;
            Velocity(avatar).z *= 0.98f;
            Velocity(avatar).y -= avatar->tuning.Gravity * dt;
            Position(avatar).y += avatar->vel.y * dt;
        }
    }
}

void AvatarLedgeState::EndStep(F32 dt) {}
void AvatarLedgeState::AfterSteps() {}
int AvatarLedgeState::AvatarState_v16(CActor* other, Contact* contact, int arg) { return lbl_80407084; }

// The interface of the actor it hangs on.
ActorInterface* AvatarLedgeState::AvatarState_v19()
{
    CActor* actor = (CActor*)CAvatar__GetNoCollideActor((char*)avatar);
    if (actor) return (ActorInterface*)(CollisionInterface*)actor->collision;
    return 0;
}

void AvatarLedgeState::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    AvatarLedgeState_v31();
}

// Takes hold: the actor of the ledge is told that the avatar is on it, with a mass of 1.
int AvatarLedgeState::AvatarLedgeState_v31()
{
    CActor* actor = base;
    flags = (flags | LEDGE_ATTACHED) & ~LEDGE_FALLING;
    if (actor && IsType(actor, kClass_Simple)) ((CSimple*)actor)->Simple_v48(avatar, 1.0f);
}

// Event of the animation: nothing holds the avatar any more.
extern "C" void LedgeGravity(AvatarLedgeState* self) { self->flags |= LEDGE_FALLING; }
