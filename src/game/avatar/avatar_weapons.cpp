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
void fn_8011E288(AvatarWeapons* self, int always);
void fn_8011E308(AvatarWeapons* self, int);
void fn_8011E528(AvatarWeapons* self);
void fn_8011E590(AvatarWeapons* self, int type, int hand);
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

static inline Weapon* CurrentWeapon(AvatarWeapons* self) { return (Weapon*)fn_800863A8((char*)&self->inventory, 1); }
static inline void Rumble(CAvatar* avatar, int strength)
{
    ((ControllerMap*)fn_8010F250((char*)avatar))->device->StartRumbleFor(500, strength, 0);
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
void fn_8011D9E4(AvatarWeapons* self, WeaponRegistry* registry)
{
    if (registry) {
        self->inventory.registry = registry;
        fn_8011DA38(self, (U16)((CWorld*)fn_80066874())->setup->level);
    }
    self->launch = 0;
    self->collisionEnabled = 0;
}

void fn_8011DA38(AvatarWeapons* self, int level) {}

// Every frame: tests what the current weapon touches and hits it. A melee weapon hits each actor only once in a swing, with
// sound, rumble and the script variable meleeWeaponHit; hitActors is emptied when the collision is disabled.
void fn_8011DA3C(AvatarWeapons* self)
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
                            fn_80078084(weapon, &hit.pos);
                            CActor_SetAnimScriptVarInt((char*)self->avatar, "meleeWeaponHit", 1, TS_THREAD_ANIM);
                            if (HasSecondAnimation(self->avatar->ts))
                                CActor_SetAnimScriptVarInt((char*)self->avatar, "meleeWeaponHit", 1, TS_THREAD_ANIM2);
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
void fn_8011E288(AvatarWeapons* self, int always)
{
    Weapon* weapon = CurrentWeapon(self);
    if (!weapon) return;
    if (!weapon->def->GetKind() && !always) return;
    if (weapon->model->flags & kInstanceHidden) fn_80084C54((char*)weapon);
}

// Hides the current weapon. The second argument is not used.
void fn_8011E308(AvatarWeapons* self, int)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) {
        weapon->def->GetKind();
        fn_80084C18((char*)weapon);
    }
}

// Position of the current weapon, not set if there is none.
Vec3f fn_8011E364(AvatarWeapons* self)
{
    Weapon* weapon = CurrentWeapon(self);
    Vec3f pos;
    if (weapon) pos = weapon->model->mtx.Pos();
    return pos;
}

// Every frame: moves the current weapon with the hand and fires it if a launch was asked for.
void fn_8011E3FC(AvatarWeapons* self)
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
            if (self->avatar->inventory->Has(13)) fn_8011BDD8(self->avatar->inventory, 1);
        }
    }
}

// Launches the weapon in this frame.
void fn_8011E528(AvatarWeapons* self) { self->launch = 1; }

// Script method: hand and type of the new weapon.
void NewWeapon(AvatarWeapons* self, int thread)
{
    int hand = ts_PopInt(self->avatar->ts, thread);
    int type = ts_PopInt(self->avatar->ts, thread);
    fn_8011E590(self, type, hand);
}

// Adds a weapon of this type and selects it.
void fn_8011E590(AvatarWeapons* self, int type, int hand)
{
    WeaponInventory* inventory = &self->inventory;
    fn_800862D4((char*)inventory, type);
    fn_80086358(inventory, type);
    self->hand = hand;
}

void WeaponHide(AvatarWeapons* self) { fn_8011E308(self, 0); }

void WeaponShow(AvatarWeapons* self) { fn_8011E288(self, 1); }

void WeaponLaunch(AvatarWeapons* self) { fn_8011E528(self); }

// The same for the states of the avatar.
void fn_8011E644(AvatarWeapons* self) { fn_8011E528(self); }

void WeaponEnableCollision(AvatarWeapons* self, int thread)
{
    self->collisionEnabled = fn_801150AC((char*)self->avatar, thread) != 0;
}

void fn_8011E6A8(AvatarWeapons* self, int enable) { self->collisionEnabled = enable; }

// Can the avatar tie itself to this actor (CAvatar::tetherTarget)?
int fn_8011E6B0(AvatarWeapons* self, CActor* actor)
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
