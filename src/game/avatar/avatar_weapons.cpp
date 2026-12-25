// AvatarWeapons, the weapons of the avatar: the methods that its animation scripts call, the hits of a swing, and the shots.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/weapons.h"
#include "game/world.h"
#include "game/inline/helpers.h"

extern "C" {
void RegisterMethod(CAvatar* avatar, Functor* handler, const char* name, int) asm("AvatarRegisterScriptMethod");
}

#ifndef WHOLE_UNIT
extern template struct EventFunctor<AvatarWeapons>;
#endif

static inline Weapon* CurrentWeapon(AvatarWeapons* self) { return (Weapon*)WeaponInventory__GetCurrent(&self->inventory, 1); }
static inline void Rumble(CAvatar* avatar, int strength)
{
    (CAvatar__GetControllerMap(avatar))->device->StartRumbleFor(500, strength, 0);
}
static inline int HasSecondAnimation(const ts_Actor* ts)
{
    int has = 1;
    if (ts->threads[TS_THREAD_ANIM2] == 0) has = 0;
    return has;
}

AvatarWeapons::AvatarWeapons(CAvatar* a) : inventory(0), hitActors(8)
{
    hand = 1;
    hitsEnabled = 1;
    avatar = a;
    shotDirection.Zero();
    scale = 1.0f;
    onNewWeapon.owner = this;
    onNewWeapon.fn = &AvatarWeapons::NewWeapon;
    RegisterMethod(avatar, &onNewWeapon, "NewWeapon", 0);
    RegisterMethod(avatar, onWeaponHide.Set(this, &AvatarWeapons::WeaponHide), "WeaponHide", 0);
    RegisterMethod(avatar, onWeaponShow.Set(this, &AvatarWeapons::WeaponShow), "WeaponShow", 0);
    RegisterMethod(avatar, onWeaponLaunch.Set(this, &AvatarWeapons::WeaponLaunch), "WeaponLaunch", 0);
    RegisterMethod(avatar, onWeaponEnableCollision.Set(this, &AvatarWeapons::WeaponEnableCollision),
                   "WeaponEnableCollision", 0);
}

extern "C" {
void AvatarWeapons__Init(AvatarWeapons* self, WeaponRegistry* registry)
{
    if (registry) {
        self->inventory.registry = registry;
        AvatarWeapons__SetLevel(self, (U16)CWorld__GetInstance()->setup->level);
    }
    self->launch = 0;
    self->collisionEnabled = 0;
}

void AvatarWeapons__SetLevel(AvatarWeapons* self, int level) {}

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess.
#ifdef WHOLE_UNIT
void AvatarWeapons__Dropped1(AvatarWeapons* self) { self->shotDirection.Zero(); }
void AvatarWeapons__Dropped2(AvatarWeapons* self) { self->shotDirection.Set(0.0f, 0.0f, 1.0f); }
void AvatarWeapons__Dropped3(AvatarWeapons* self) { self->shotDirection.Set(0.0f, 1.0f, 0.0f); }
void AvatarWeapons__Dropped4(AvatarWeapons* self) { self->shotDirection.Set(0.0f, 1.0f, 1.0f); }
void AvatarWeapons__Dropped5(AvatarWeapons* self) { self->scale = 0.0f; }
#endif

// Every frame: tests what the current weapon touches and hits it. A melee weapon hits each actor only once in a swing, with
// sound, rumble and the script variable meleeWeaponHit; hitActors is emptied when the collision is disabled.
void AvatarWeapons__UpdateHits(AvatarWeapons* self)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) {
        RayHit hit;
        self->hit = weapon->TestHit(self->avatar, &hit, &self->hitActors);
        if (self->hit) {
            if (self->hitsEnabled == 1) {
                S32 result(0);
                if (hit.actor) {
                    if (weapon->def->GetKind() || FindActor(self->hitActors, hit.actor) == -1) {
                        PoolMark mark;
                        mark.Take(&gCollision->pool);
                        self->hitActors.Add(hit.actor);
                        if (!weapon->def->GetKind()) {
                            MeleeWeapon__PlayHitEffects((MeleeWeapon*)weapon, &hit.pos);
                            CActor__SetAnimScriptVarInt(self->avatar, "meleeWeaponHit", 1, TS_THREAD_ANIM);
                            if (HasSecondAnimation(self->avatar->ts))
                                CActor__SetAnimScriptVarInt(self->avatar, "meleeWeaponHit", 1, TS_THREAD_ANIM2);
                            if (self->avatar->hitFlags & 8) Rumble(self->avatar, 456);
                            else if (self->avatar->hitFlags & 2) Rumble(self->avatar, 406);
                            else Rumble(self->avatar, 336);
                        }
                        // The last argument should be hit.surface, but the pointer to the contact is passed.
                        if (((CProtagonist*)(CActor*)hit.actor)->HitByWeapon(self->avatar, weapon, &hit.pos, &hit.normal,
                                weapon->GetDamage(), weapon->GetForce(), (char*)&hit.actor->vel, &result, (int)hit.contact)) {
                            if (weapon->def->GetKind()) self->collisionEnabled = 0;
                        }
                        mark.Release();
                        mark.Release();
                    }
                }
            } else {
                self->hit = 0;
            }
        }
        if (!self->collisionEnabled) FreeActors(self->hitActors);
    } else {
        FreeActors(self->hitActors);
    }
}

// Shows the current weapon if it is hidden: a melee weapon only with `always`.
void AvatarWeapons__Show(AvatarWeapons* self, int always)
{
    Weapon* weapon = CurrentWeapon(self);
    if (!weapon) return;
    if (!weapon->def->GetKind() && !always) return;
    if (weapon->model->flags & kInstanceHidden) Weapon__Show(weapon);
}

// Hides the current weapon. The second argument is not used.
void AvatarWeapons__Hide(AvatarWeapons* self, int)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) {
        weapon->def->GetKind();
        Weapon__Hide(weapon);
    }
}

// Position of the current weapon, not set if there is none.
Vec3f AvatarWeapons__GetWeaponPos(AvatarWeapons* self)
{
    Weapon* weapon = CurrentWeapon(self);
    Vec3f pos;
    if (weapon) pos = weapon->model->mtx.Pos();
    return pos;
}

// Every frame: moves the current weapon with the hand and fires it if a launch was asked for.
void AvatarWeapons__UpdateWeapon(AvatarWeapons* self)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) {
        short ticks = (short)(gTime.dt * (float)kScriptTicksPerSecond);
        weapon->Update(self->avatar, self->hand, self->collisionEnabled, &self->shotDirection, ticks, &self->launch,
                       self->scale, self->hasTarget ? &self->target : 0, 0);
        if (self->launch) {
            self->avatar->weapons.scale = 1.0f;
            self->launch = 0;
            // A magic sphere is put away as soon as it is thrown.
            if (self->avatar->inventory->Has(AVATAR_ITEM_MAGIC_SPHERE)) AvatarInventory__ClearHand(self->avatar->inventory, 1);
        }
    }
}

// Launches the weapon in this frame.
void AvatarWeapons__Launch(AvatarWeapons* self) { self->launch = 1; }

// Script method: hand and type of the new weapon.
void NewWeapon(AvatarWeapons* self, int thread)
{
    int hand = ts_PopInt(self->avatar->ts, thread);
    int type = ts_PopInt(self->avatar->ts, thread);
    AvatarWeapons__SetWeapon(self, type, hand);
}

// Adds a weapon of this type and selects it.
void AvatarWeapons__SetWeapon(AvatarWeapons* self, int type, int hand)
{
    WeaponInventory* inventory = &self->inventory;
    WeaponInventory__Add(inventory, type);
    WeaponInventory__Select(inventory, type);
    self->hand = hand;
}

void WeaponHide(AvatarWeapons* self) { AvatarWeapons__Hide(self, 0); }

void WeaponShow(AvatarWeapons* self) { AvatarWeapons__Show(self, 1); }

void WeaponLaunch(AvatarWeapons* self) { AvatarWeapons__Launch(self); }

// The same for the states of the avatar.
void AvatarWeapons__LaunchNow(AvatarWeapons* self) { AvatarWeapons__Launch(self); }

void WeaponEnableCollision(AvatarWeapons* self, int thread)
{
    self->collisionEnabled = AvatarPopInt(self->avatar, thread) != 0;
}

void AvatarWeapons__SetCollisionEnabled(AvatarWeapons* self, int enable) { self->collisionEnabled = enable; }

// Can the avatar tie itself to this actor (CAvatar::tetherTarget)?
int AvatarWeapons__CanTether(AvatarWeapons* self, CActor* actor)
{
    bool removed = false;
    if (actor->dying && actor->holdCount <= 0) removed = true;
    if (removed) return 0;
    if (IsType(actor, kClass_Simple)) {
        switch (((CSimple*)actor)->actorType) {
        case ACTOR_TIKIMENGRUNT:
        case ACTOR_NIGHTMAREIMP:
        case ACTOR_BLOBBIE:
        case ACTOR_GRAPNEL_POLE:
            return 1;
        }
    }
    return 0;
}
}
