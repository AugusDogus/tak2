// AvatarWeapons, the weapons of the avatar: the methods that its animation scripts call, the hits of a swing, and the shots.
#define OWNS_8011D3C0
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/weapons.h"
#include "game/world.h"

extern "C" {
void RegisterMethod(CAvatar* avatar, Functor* handler, const char* name, int) asm("AvatarRegisterScriptMethod");

void fn_8011DA38(AvatarWeapons* self, int level);
void AvatarWeapons__Show(AvatarWeapons* self, int always);
void AvatarWeapons__Hide(AvatarWeapons* self, int);
void AvatarWeapons__Launch(AvatarWeapons* self);
void AvatarWeapons__SetWeapon(AvatarWeapons* self, int type, int hand);
}

// Weapon with power before target in Update: the arguments are loaded in this order.
class WeaponUpdater {
public:
    char unk_00[0x50];
    virtual void Weapon_v00() = 0;
    virtual void Update(CActor* owner, int part, int active, Vec3f* dir, short ticks, S32* fire, float power, Vec3f* target,
                        int spread) = 0;
};

extern template struct EventFunctor<AvatarWeapons>;

static inline Weapon* CurrentWeapon(AvatarWeapons* self) { return (Weapon*)WeaponInventory__GetCurrent((char*)&self->inventory, 1); }
static inline void Rumble(CAvatar* avatar, int strength)
{
    ((ControllerMap*)CAvatar__GetControllerMap((char*)avatar))->device->StartRumbleFor(500, strength, 0);
}
static inline int FindActor(const RingRef<CActor>& actors, CActor* actor)
{
    if (!actors.r) return -1;
    unsigned n = actors.r->count;
    for (unsigned i = 0; i < n; i++)
        if (actors.r->At(i) == actor) return i;
    return -1;
}
static inline void FreeActors(RingRef<CActor>& actors)
{
    actors.Clear();
    actors.r->Free();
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
    unk_3BC = 1;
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
        fn_8011DA38(self, (U16)((CWorld*)CWorld__GetInstance())->setup->level);
    }
    self->launch = 0;
    self->collisionEnabled = 0;
}

void fn_8011DA38(AvatarWeapons* self, int level) {}

// Every frame: tests what the current weapon touches and hits it. A melee weapon hits each actor only once in a swing, with
// sound, rumble and the script variable meleeWeaponHit; hitActors is emptied when the collision is disabled.
void AvatarWeapons__UpdateHits(AvatarWeapons* self)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) {
        RayHit hit;
        self->hit = weapon->TestHit(self->avatar, &hit, &self->hitActors);
        if (self->hit) {
            if (self->unk_3BC == 1) {
                S32 result(0);
                if (hit.actor) {
                    if (weapon->def->GetKind() || FindActor(self->hitActors, hit.actor) == -1) {
                        PoolMark mark;
                        mark.Take(&gCollision->pool);
                        self->hitActors.Add(hit.actor);
                        if (!weapon->def->GetKind()) {
                            MeleeWeapon__PlayHitEffects(weapon, &hit.pos);
                            CActor__SetAnimScriptVarInt((char*)self->avatar, "meleeWeaponHit", 1, TS_THREAD_ANIM);
                            if (HasSecondAnimation(self->avatar->ts))
                                CActor__SetAnimScriptVarInt((char*)self->avatar, "meleeWeaponHit", 1, TS_THREAD_ANIM2);
                            if (self->avatar->hitFlags & 8) Rumble(self->avatar, 456);
                            else if (self->avatar->hitFlags & 2) Rumble(self->avatar, 406);
                            else Rumble(self->avatar, 336);
                        }
                        // The last argument should be hit.surface, the original passes the pointer to the contact.
                        if (((CProtagonist*)(CActor*)hit.actor)->Protagonist_v35(self->avatar, weapon, &hit.pos, &hit.normal,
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
    if (weapon->model->flags & kInstanceHidden) Weapon__Show((char*)weapon);
}

// Hides the current weapon. The second argument is not used.
void AvatarWeapons__Hide(AvatarWeapons* self, int)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) {
        weapon->def->GetKind();
        Weapon__Hide((char*)weapon);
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
        ((WeaponUpdater*)weapon)->Update(self->avatar, self->hand, self->collisionEnabled, &self->shotDirection, ticks,
                                         &self->launch, self->scale, self->hasTarget ? &self->target : 0, 0);
        if (self->launch) {
            self->avatar->weapons.scale = 1.0f;
            self->launch = 0;
            // Item 13 is put away as soon as it is thrown.
            if (self->avatar->inventory->Has(13)) AvatarInventory__ClearHand(self->avatar->inventory, 1);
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
    WeaponInventory__Add((char*)inventory, type);
    WeaponInventory__Select(inventory, type);
    self->hand = hand;
}

void WeaponHide(AvatarWeapons* self) { AvatarWeapons__Hide(self, 0); }

void WeaponShow(AvatarWeapons* self) { AvatarWeapons__Show(self, 1); }

void WeaponLaunch(AvatarWeapons* self) { AvatarWeapons__Launch(self); }

// The same for the states of the avatar.
void fn_8011E644(AvatarWeapons* self) { AvatarWeapons__Launch(self); }

void WeaponEnableCollision(AvatarWeapons* self, int thread)
{
    self->collisionEnabled = AvatarPopInt((char*)self->avatar, thread) != 0;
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
