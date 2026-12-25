#ifndef GAME_INLINE_AVATAR_HELPERS_H
#define GAME_INLINE_AVATAR_HELPERS_H
// Small helpers that several files about the avatar use.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/world.h"
#include "game/query.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "math/geom.h"
#include "game/camera.h"
#ifndef UNIT_COPIES       // the unit game includes it in its place
#include "game/devices.h"
#endif
#include "game/events.h"
#include "game/floater.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/level.h"
#include "game/path.h"

// The event handler of an actor that is a CSimple, 0 for no actor.
static inline EventHandler* Handler(CActor* actor) { return (CSimple*)actor; }

static inline int Cast(CQueryXZ& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }
static inline ControllerMap* Pad(const AvatarInput* input) { return input->pad; }
static inline void SelectWeapon(AvatarWeapons* weapons, int type, int hand)
{
    WeaponInventory__Select(&weapons->inventory, type);
    weapons->hand = hand;
}

// Lets the pitch approach an angle, at most a quarter turn.
static inline void SetPitch(AvatarModeUpdraft* mode, float pitch, float timeConstant)
{
    mode->pitchTo.byAngle = 1;
    if (pitch < -kHalfPI) mode->pitchTo.want = -kHalfPI;
    else if (pitch > kHalfPI) mode->pitchTo.want = kHalfPI;
    else mode->pitchTo.want = pitch;
    mode->pitchTo.timeConstant = timeConstant;
}

static inline void SetYawRate(AvatarModeUpdraft* mode, float rate, float timeConstant)
{
    mode->yawTo.byAngle = 0;
    mode->yawTo.want = rate;
    mode->yawTo.timeConstant = timeConstant;
}

static inline void SetSpeed(AvatarModeUpdraft* mode, float speed, float timeConstant)
{
    mode->speed = speed;
    mode->speedTimeConstant = timeConstant;
}

static inline void SetClimb(AvatarModeUpdraft* mode, float climb, float timeConstant)
{
    mode->climb = climb;
    mode->climbTimeConstant = timeConstant;
}

enum { kFollowSwingBehind = 0x5000000 };
// Another creature that can be ridden. No name of the type table has this number.
enum { ACTOR_TYPE_15 = 15 };

// What the swimmer does, AvatarSwimSubmerged::command. The animation script gets it as "swimCommand", with SWIM_STROKE for a dive.
enum SwimCommand {
    SWIM_GLIDE = 0,         // the A button is up
    SWIM_KICK = 1,          // the A button is held
    SWIM_STROKE = 2,
    SWIM_DIVE = 3           // from the surface
};

// Rows, by the keys of the default mapping, and columns of AvatarInputMap::handlers.
enum { INPUT_B = 0, INPUT_Y = 2, INPUT_A = 4, INPUT_X = 5 };
enum { INPUT_PRESSED = 0, INPUT_RELEASED = 1 };

enum { INTERACT_PICK_UP = 9 };

// Animations of the avatar; the high byte is the class.
enum {
    ANIM_CLASS_MASK = 0xFF00,
    ANIM_WALL_SPLAT = 0x1C00,
    ANIM_STAND = 0x100,
    ANIM_GLIDE = 0x5400,
    ANIM_FLOAT = 0x4900,
    ANIM_CATCH = 0x5B00
};
// Hints by number, with their texts.
enum { HINT_NONE = 0 };

// CAvatar::nearbyKinds
enum {
    NEARBY_SHEEP = 1,
    NEARBY_ROPE = 2
};

// More items of the avatar (AvatarItem).
enum {
    ITEM_THWARK = 5,
    ITEM_MAGIC_SPHERE = 13
};

// AvatarRoamTrampoline::step at the start.
enum {
    STEP_NONE = 0,
    STEP_BOUNCE = 1,
    STEP_LAUNCH = 2,        // gets ready to be thrown by a catapult
    STEP_LEAVE_A = 3,       // leaves the pad turned by -45 degrees
    STEP_LEAVE_B = 4        // by 45 degrees
};

// AvatarLedgeState::flags
enum { LEDGE_ATTACHED = 0x1 };

static inline int AnimationLabel(CAvatar* avatar) { return avatar->ts->threads[TS_THREAD_ANIM]->label; }
static inline int WearsGuise(AvatarInventory* inventory)
{
    int wears = 1;
    if (inventory->guise == 0) wears = 0;
    return wears;
}

// CAvatar::heldWeapon, the weapon in use
enum { WEAPON_MELEE = 0, WEAPON_BOLAS = 1 };

static inline void Bind(AvatarInputMap& map, int input, int event, Functor* handler) { map.handlers[input][event] = handler; }
static inline int OnGround(const AvatarModeRoam* mode) { return mode->onGround; }
static inline bool HasJuju(CAvatar* avatar, float cost)
{
    return AvatarInventory__GetAmount(avatar->inventory, AVATAR_ITEM_JUJU) >= cost;
}

static inline void SpendJuju(CAvatar* avatar, float cost) { AvatarInventory__PayJuju(avatar->inventory, 0, cost); }
static inline void SetControl(CAvatar* avatar, int on) { S32 v = on; avatar->control->Set(&v); }
static inline bool WearsAnyGuise(AvatarInventory* inventory)
{
    bool wears = true;
    if (!inventory->guise) wears = false;
    return wears;
}

static inline int Bool(int v) { int r = 0; if (v) r = 1; return r; }
// Sent when a setting has changed; the modes and states then get TuningChanged.
enum { kEventSettingsChanged = EVENT_TO_AVATARS | 0x10 };

// AvatarRopeState::gear
enum RopeGear {
    ROPE_GEAR_UP = 0,
    ROPE_GEAR_IDLE = 1,
    ROPE_GEAR_DOWN = 2
};

static inline void SetSegment(RayShape& ray, const Vec3f& a, const Vec3f& b)
{
    ray.Start() = a;
    ray.Dir() = b - a;
}

static inline void FreeVelocity(AvatarModeUpdraft* mode)
{
    mode->fixedVelocity = 0;
    ZeroVec(mode->velocity);
}

static inline void SetToes(AvatarModeRoam* mode, U8 left, U8 right)
{
    mode->toesLeftBone = left;
    mode->toesRightBone = right;
}

static inline bool SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    return a > 0.0f && b > 0.0f;
}

// Names a step of the movement for a debug output that is gone. Only the texts are left in the game.
static inline void TraceMovement(const char* step) {}

#endif
