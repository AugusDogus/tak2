// The avatar and what it touches: its model at the end of a frame, collision with other actors, hits, and its frame of
// reference as others see it.
#define OWNS_801133F0
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/level.h"
#include "game/lodbounds.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/vtab.h"
#include "game/weapons.h"
#include "game/world.h"

// Weapon types that the avatar can block.
enum {
    kWeaponAcorn = 6,
    kWeaponInvisible = 0x1A         // its model is null.dbl
};

// Moves of AvatarInteractState.
enum { kInteractRiftKill = 21 };

// The shapes near the avatar, for its bone chains.
struct NearbyShapes : Colliders {
    GP(CollisionShape) buffer[50];

    NearbyShapes() { count = 0; capacity = 50; items = buffer; }
    void Collect(PooledListChunk* list)
    {
        if (!list) return;
        for (Contact* c = list->items; c; c = c->next)
            for (Touch* t = c->touches; t; t = t->next) {
                if (count >= capacity) return;
                items[count++] = t->b;
            }
    }
};

// AvatarMode with the arguments of Hit in their real order: the numbers before the kind.
struct HitMode {
    GP(CAvatar) avatar;
    VS8(a) VS3(b)
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, float force, float damage, int kind, int a, int b);
};

extern "C" {
extern F32 lbl_80406F8C;                // 180 / pi
// Bits of the result of CProtagonist::Protagonist_v29.
extern U32 lbl_8040706C;                // 1: no collision
extern U32 lbl_80407070;                // 2: cannot be pushed
// Results of CProtagonist::Protagonist_v31.
extern S32 lbl_80407084;                // 0: ignored
extern S32 lbl_80407090;                // 4: the avatar has to be pushed out of the contact
extern S32 lbl_80407094;                // 3: it was pushed out

int CAvatar__NeedsPushOut(CAvatar* self, CActor* other, Contact** contact, int test, F32* share);
void AvatarSetScriptVarFloat(CAvatar* self, const char* name, float value, int thread);
}

static inline EventHandler* Handler(CActor* actor) { return (CSimple*)actor; }
static inline Vec3f Center(const CSimple* actor) { return actor->obbCenter; }

// The model after all movement: bone chains with the shapes around them, animation, bounds, weapon, collision volumes.
void CAvatar::Actor_v12()
{
    Vec3f lo;
    Vec3f hi;
    state->AvatarState_v13();
    NearbyShapes nearby;
    if (CActor__GetChainBounds(this, &lo, &hi)) {
        gCollision->pool.Rewind();
        CQueryAabb query;
        query.Ignore(this);
        query.excludeMask = kLayer00000002.Plus(kLayer00000004).Plus(kLayer02000000).Plus(kLayer80000000);
        query.box.Set(lo, hi);
        nearby.Collect(gCollision->Find(&query));
    }
    CActor__SetChainUpdateMode(this, &nearby);
    if (mode != AVATAR_MODE_SWIM) AvatarSetScriptVarFloat(this, "currentTime", gTime.time, TS_THREAD_ANIM);
    if (stunTime > 0.0f) forceAnimation = 1;
    CActor__Animate(this, forceAnimation, 0);
    forceAnimation = 0;
    Actor_v20();
    ts->UpdateBounds();
    if (!(gGame->cutscenePlayer->flags & 0x800)) AvatarWeapons__UpdateWeapon((char*)&weapons);     // not while a cutscene runs
    if (Protagonist_v36()) CProtagonist__UpdateVolumes(this);
}

// CAvatar::StageEntity_v01. The state chooses the shapes, the box of the avatar if it has no choice.
extern "C" CollisionInterface* CAvatar__GetCollisionInterface(CAvatar* self, CStageEntity* other)
{
    if (other == self->ignoreActor) return 0;
    CollisionInterface* shapes = self->state->AvatarState_v14(other);
    if (!shapes) {
        CollisionInterface& own = *self;
        shapes = &own;
    }
    return shapes;
}

void* CAvatar::CollisionInterface_v00() { return &box; }

// Pickups cannot push the avatar.
int CAvatar::Protagonist_v29(CActor* other)
{
    if (IsType(other, kClass_Pickup)) return lbl_80407070;
    return pushHint;
}

int CAvatar::Protagonist_v30(CActor* other, Contact* contact, U32* mine, U32* theirs)
{
    return state->AvatarState_v15(other, contact, mine, theirs);
}

// If the state leaves the contact to the avatar, it moves out of it along the normal, 0.01 units farther than needed.
int CAvatar::Protagonist_v31(CActor* other, Contact* contact, int arg)
{
    int result = state->AvatarState_v16(other, contact, arg);
    if (result & lbl_80407090) {
        F32 share;
        F32 back;
        F32 front;
        Vec3f point;
        Vec3f normal;
        if (!CAvatar__NeedsPushOut(this, other, &contact, arg, &share) || !Contact__GetPlane(contact, &point, &normal))
            return lbl_80407084;
        Contact__GetDepths(contact, &point, &normal, &back, &front);
        float push = 0.01f;
        if (this == contact->b) {
            Negate(normal);
            if (share >= 0.0f) push += (1.0f - share) * front;
            else push += front - share * back;
        } else {
            if (share >= 0.0f) push += (1.0f - share) * back;
            else push += back - share * front;
        }
        pos += normal * push;
        worldCenter = center * rot + pos;
        feet = feetOffset * rot + pos;
        return lbl_80407094;
    }
    return result;
}

// Something to hold on to: ropes and ziplines while the avatar is on foot or swims, the rest is for the state. A dead
// avatar takes nothing.
int CAvatar::Protagonist_v32(CActor* other, Contact* contact)
{
    if (healthState > 2) return 0;
    if (IsType(other, kClass_Rope)) {
        int current = mode;
        if (current == AVATAR_MODE_ROAM || current == AVATAR_MODE_SWIM) return AvatarModeRope__TryRetrieve(&ropeMode, (CRope*)other);
    }
    if (IsType(other, kClass_Zipline)) {
        int current = mode;
        if (current == AVATAR_MODE_ROAM || current == AVATAR_MODE_SWIM) return AvatarModeZipline__TryGrab(&ziplineMode, (CZipline*)other);
    }
    return state->AvatarState_v17(other, contact);
}

// Touches something. A rift kill floater pulls the avatar at 6.5 units per second to a point 13 units behind its centre and
// kills it after 3.5 seconds.
void CAvatar::Protagonist_v33(CActor* other, Contact* contact)
{
    if (kClass_Simple[0].Is(other->type.value) && ((CSimple*)other)->actorType == ACTOR_RIFT_KILL_FLOATER &&
        mode != AVATAR_MODE_INTERACT) {
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | 0xEE, 0, this, Handler(other));
        interactMode.state.goal = Unit(other->rot.Fwd());
        interactMode.state.goal *= -13.0f;
        interactMode.state.goal += Center((CSimple*)other);
        interactMode.state.goalVelocity = interactMode.state.goal - Pos();
        interactMode.state.goalVelocity.Normalize();
        interactMode.state.goalVelocity *= 6.5f;
        interactMode.state.unk_278 = 0;
        AddY(pos, 0.1f);
        AvatarInteractState__Start((char*)&interactMode.state, kInteractRiftKill);
        CActor__MarkForDeath(this, 3.5f);
        if (camera->stack.CurrentId() == kStickCam) ((StickCamera*)CameraList__Find(&camera->stack, kStickCam))->eyeLocked = 1;
    }
    state->Touch(other, contact);
}

extern "C" {
// Whether the avatar has to move out of a contact, 0 if not. With `test` the two are tested again and *contact becomes
// the new contact. *share: 0 if the avatar only moves back to the plane of the contact, -1 if by the whole overlap.
int CAvatar__NeedsPushOut(CAvatar* self, CActor* other, Contact** contact, int test, F32* share)
{
    *share = -1.0f;
    if (IsType(other, kClass_Protagonist)) {
        U32 hint = ((CProtagonist*)other)->Protagonist_v29(self);
        if (hint & lbl_8040706C) return 0;
        if (IsType(other, kClass_Pickup)) return 0;
        bool isDevice = true;
        if (!(other->category.v & kLayer00000004.v)) isDevice = false;
        if (isDevice) return 0;
        if (!(hint & lbl_80407070)) {
            if (test) {
                MarkPool* pool = &gCollision->pool;
                pool->Rewind();
                *contact = (Contact*)CStageEntity__TestContact(self, other, pool);
                if (!*contact) return 0;
            } else if (self == (*contact)->a) {
                *share = 0.0f;
            }
        }
    }
    return 1;
}
}

// A hit: ends the charge, tells the attacker unless it is about to be removed, and the level. The mode reacts if the avatar
// is not invulnerable. `normal` is a Vec3f*, c the result pointer of Protagonist_v35.
int CAvatar::Damage(CActor* by, int kind, Vec3f* point, int normal, F32 damage, F32 force, int b, int c, int d)
{
    charge = 0.0f;
    bool removed = false;
    if (by->dying && by->holdCount <= 0) removed = true;
    if (!removed) CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | 0x37, 0, this, by);
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0x37, 0, this, 0);
    if (invulnerableTime == 0.0f && mode != AVATAR_MODE_NONE)
        ((HitMode*)(AvatarMode*)modes[mode])->Hit(*point, *(Vec3f*)normal, force, damage, kind, -1, c);
    return 1;
}

// Hit by a weapon. While bit 0x10000 of the script flags is set, acorns and projectiles of type 0x1A from anywhere but the
// 20 degrees on each side of the back are blocked.
int CAvatar::Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 damage, F32 force, char* xf,
    S32* result, int surface)
{
    if (ts->scriptFlags & 0x10000) {
        Vec3f unused;                   // has its place on the stack
        F32 angle;
        Camera__TryComputeHeadingBetweenXZPoints(&pos, point->x, point->z, &angle);
        angle = WrapPi(angle * lbl_80406F88 - WrapPi(yaw)) * lbl_80406F8C;
        if (Abs(angle) <= 160.0f && (weapon->def->type == kWeaponAcorn || weapon->def->type == kWeaponInvisible)) {
            weapon->deflected = 1;
            ProjectileWeaponDef* def = (ProjectileWeaponDef*)(WeaponDef*)weapon->def;
            if (def->missile.blockEffect)
                ParticleEffect__Spawn(def->missile.blockEffect, point, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            return 0;
        }
    }
    return Damage(by, weapon->def->type, point, (int)normal, damage, force, (int)xf, (int)result, surface);
}

void CAvatar::Protagonist_v43(int arg) { state->AvatarState_v20(arg); }

// The frame of the avatar for others: points, velocity of a point, directions.
Vec3f CAvatar::ActorInterface_v06(const Vec3f& point) { return ObbShape::Rows(point - pos, rot); }
Vec3f CAvatar::ActorInterface_v07(const Vec3f& point) { return pos + point * rot; }
Vec3f CAvatar::ActorInterface_v08(const Vec3f& point) { return vel + Cross(pos - point, angVel * rot); }
Vec3f CAvatar::ActorInterface_v09(const Vec3f& dir) { return ObbShape::Rows(dir, rot); }
Vec3f CAvatar::ActorInterface_v10(const Vec3f& dir) { return dir * rot; }

int CAvatar::ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part) { return *tuning.surfaceId; }

ActorInterface* CAvatar::ActorInterface_v18() { return state->AvatarState_v19(); }

// Computes noCollide: keeps the value that is there.
extern "C" void CAvatar__ComputeNoCollide(CAvatar* self) { self->noCollideValue.valid = 1; }
