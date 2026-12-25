// AvatarRoamBoomDust: the avatar lifts an exploding barrel, carries it and throws it. A barrel can leave a trail of boom dust,
// which burns down like a fuse: where a puff goes off it breaks the barrel and, if the barrel asks for it, piles of boom dust.
#define OWNS_8015AF5C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"
#include "math/geom.h"

extern "C" {
extern Vec3f zeroVector asm("lbl_803D613C");
extern S32 randomSeed asm("lbl_80405F88");
int CreateEmitter(const char* name, Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillEmitter(int emitter) asm("ParticleEmitter__Kill");
int PlayLoop(const char* name, Vec3f* pos, int, S32* handle, float volume, float pitch) asm("Sound__Play3DWithVolumePitch");
CActor* FindNearestSimple(S32* types, int count, Vec3f* pos, CActor* except) asm("CActorMgr__FindNearestOfTypesToPoint");

CActor* AvatarRoamBoomDust__FindBarrel(CAvatar* avatar);
void AvatarRoamBoomDust__SpawnPuff(AvatarRoamBoomDust* self, int force);
}

// Animations of the avatar in this state.
enum {
    ANIM_CARRY_START = 0x6200,
    ANIM_CARRY_WALK = 0x6300,
    ANIM_CARRY_STAND = 0x6400,
    ANIM_CARRY_LIFT = 0x6500,
    ANIM_CARRY_THROW = 0x6600,
    ANIM_CARRY_DONE = 0x6601
};
// The animations of the barrel that go with them.
enum {
    ANIM_BARREL_WALK = 0x100,
    ANIM_BARREL_STAND = 0x200,
    ANIM_BARREL_LIFT = 0x300,
    ANIM_BARREL_THROW = 0x400
};

const int kNoReceiveShadows = 0x80;     // Instance::state

static inline int CurrentAnimation(CActor* actor) { return actor->ts->threads[TS_THREAD_ANIM]->label; }
static inline void ResetFront(AvatarTuning& tuning) { tuning.minCollisionNow.front = tuning.minCollision.front; }
static inline bool HasMoveJuju(CAvatar* avatar)
{
    float need = avatar->tuning.jujuMoveCostPerSecond;
    return AvatarInventory__GetAmount(avatar->inventory, AVATAR_ITEM_JUJU) >= need;
}

// Takes the barrel over, places the avatar 0.6 units in front of it and starts to lift it. Ends the state if there is none.
void AvatarRoamBoomDust::Begin()
{
    carried = AvatarRoamBoomDust__FindBarrel(avatar);
    if (!carried) {
        AvatarModeRoam__StartStandard(mode);
        return;
    }
    CProtagonist__DisableCollision(carried);
    carried->ts->state |= kNoReceiveShadows;
    carried->ts->scriptFlags &= ~1u;
    carried->deathEvents |= EVENT_TO_AVATARS;
    CAvatar__SetInputMap(avatar, &inputs);
    mode->speedMode = 5;
    mode->yawMode = 4;
    Vec3f d = carried->Pos() - avatar->Pos();
    avatar->yaw = Yaw(d);
    SetY(d, 0.0f);
    d.Normalize();
    d *= 0.6f;
    avatar->pos = carried->pos - d;
    ZeroVec(avatar->vel);
    ZeroVec(avatar->angVel);
    CAvatar__StartAnimation(avatar, ANIM_CARRY_LIFT, 0, 0, 0, 1);
    CActor__StartAnimation(carried, ANIM_BARREL_LIFT, 0, 0, 0);
    charging = ts_GetVarInt(carried->ts, TS_THREAD_AI, "bBoomdustTrail") ? 1 : 0;
    CActor__GetBoneMatrix(carried, "main", &bone);
    unk_4CC = 2.0f;
    charge = 1.5f;
    breaksTarget = ts_GetVarInt(carried->ts, TS_THREAD_AI, "bCheckForBoomdustPiles") ? 1 : 0;
    slowed = 0;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | 0xDE, 0, avatar, (EventHandler*)(CSimple*)(CActor*)carried);
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0xFB, 0, 0, 0);
    AvatarRoamTuning__SetForm((char*)&mode->tuning, (char*)&mode->tuning.Sheep);
    AvatarRoamTuning__SetAir((char*)&mode->tuning, (char*)&mode->tuning.StandardAir);
}

// A barrel that is still carried breaks.
void AvatarRoamBoomDust::End()
{
    CActor* barrel = carried;
    if (barrel) {
        carried = 0;
        CExploder__Break(barrel, &zeroVector);
    }
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0xFC, 0, 0, 0);
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    ResetFront(avatar->tuning);
    avatar->tuning.minExtents = &avatar->tuning.minCollision;
}

// Keeps the barrel on the avatar, changes between walking and standing with the stick, and lets the barrel go when it is
// thrown. `charge`, the time that a puff burns, falls by a quarter per second, or rises while juju power is used. The
// member `slowed` tells that the collision box was made longer in front.
void AvatarRoamBoomDust::Think()
{
    if (carried) {
        if ((carried->ts->scriptFlags & 1) == 0) carried->ts->players[0].frame = avatar->ts->players[0].frame;
        carried->pos = avatar->pos;
        CSimple__SetAngleY(carried, avatar->yaw);
    }
    if (slowed == 0 && CurrentAnimation(avatar) != ANIM_CARRY_LIFT) {
        avatar->tuning.minCollisionNow.front = 1.1f;
        avatar->tuning.minExtents = &avatar->tuning.minCollisionNow;
        CGameMgr__ShowHint((char*)&gGame->hints, 7, 3.0f, 0);
        slowed = 1;
    }
    if (charging) {
        float rate = -0.25f;
        if (AvatarInventory__WantsPower(avatar->inventory) && HasMoveJuju(avatar)) rate = 0.25f;
        charge += rate * gTime.dt;
        charge = Max(charge, 0.0f);
        charge = Min(charge, 3.0f);
    }
    switch (avatar->ts->threads[TS_THREAD_ANIM]->label) {
    case ANIM_CARRY_START:
        mode->speedMode = 5;
        mode->yawMode = 4;
        if (mode->goalSpeed != 0.0f && mode->onGround) {
            CAvatar__StartAnimation(avatar, ANIM_CARRY_WALK, 0, 0, 0, 1);
            CActor__StartAnimation(carried, ANIM_BARREL_WALK, 0, 0, 0);
        }
        break;
    case ANIM_CARRY_WALK: {
        float maxSpeed = 2.0f;
        if (AvatarInventory__WantsPower(avatar->inventory) && HasMoveJuju(avatar)) maxSpeed = 3.0f;
        if (mode->goalSpeed > maxSpeed) mode->goalSpeed = maxSpeed;
        if (mode->goalSpeed == 0.0f) {
            ZeroVec(avatar->vel);
            CAvatar__StartAnimation(avatar, ANIM_CARRY_STAND, 0, 0, 0, 1);
            CActor__StartAnimation(carried, ANIM_BARREL_STAND, 0, 0, 0);
        }
        break;
    }
    case ANIM_CARRY_STAND:
        if (mode->goalSpeed != 0.0f && mode->onGround) {
            CAvatar__StartAnimation(avatar, ANIM_CARRY_WALK, 0, 0, 0, 1);
            CActor__StartAnimation(carried, ANIM_BARREL_WALK, 0, 0, 0);
        }
        break;
    case ANIM_CARRY_LIFT:
        mode->speedMode = 4;
        mode->yawMode = 5;
        break;
    case ANIM_CARRY_THROW: {
        int force = 1;
        mode->speedMode = 4;
        mode->yawMode = 5;
        if (carried && (carried->ts->scriptFlags & 1)) {
            Vec3f forward = avatar->rot.Fwd();
            Vec3f p = avatar->pos + forward * 0.6f;
            carried->pos = p;
            ZeroVec(carried->vel);
            CProtagonist__EnableCollision(carried);
            carried->ts->state &= 0x7f;   // without kNoReceiveShadows
            CQueryXZ query;
            query.includeMask = kLayerC0000000;
            query.Above(carried->pos, 0.25f);
            if (CastQuery(&query)) {
                if (carried->pos.y - 0.1f < query.end.y) {
                    int sound = AvatarRoamTuning__GetFootEffect((char*)&mode->tuning, mode->surface);
                    AvatarModeRoam__PlayLandSound(mode, sound, 0.5f);
                }
            }
            CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | 0xDF, 0, avatar, (EventHandler*)(CSimple*)(CActor*)carried);
            if (charging) AvatarRoamBoomDust__SpawnPuff(this, force);
            ResetFront(avatar->tuning);
            avatar->tuning.minExtents = &avatar->tuning.minCollision;
            carried = 0;
        }
        break;
    }
    case ANIM_CARRY_DONE:
        AvatarModeRoam__StartStandard(mode);
        break;
    }
    AvatarModeRoam__UpdateScriptLimits(mode);
}

// Drops a puff of the trail every 0.05 to 0.2 seconds, 0.1 during the throw. unk_4CC is the time to the next one.
void AvatarRoamBoomDust::AfterSteps()
{
    if (carried && charging) {
        unk_4CC -= gTime.dt;
        if (unk_4CC <= 0.0f) {
            AvatarRoamBoomDust__SpawnPuff(this, 0);
            unk_4CC = RandRange(&randomSeed, 0.05f, 0.2f);
            if (CurrentAnimation(avatar) == ANIM_CARRY_THROW) unk_4CC = 0.1f;
        }
    }
    AvatarModeRoam__AfterSteps(mode);
}

extern "C" {
// Moves the puffs, also when the state does not run. A puff falls to the floor and goes off at the end of its life: that
// breaks its barrel within 0.4 units (measured without the height) and the nearest pile of boom dust within 1 unit.
void AvatarRoamBoomDust__UpdatePuffs(AvatarRoamBoomDust* self, float dt)
{
    if (self->puffsActive) {
        int live = 0;
        for (int i = 0; i < 32; i++) {
            if (self->puffs[i].effect == 0) continue;
            live++;
            Vec3f p = Emitter__GetWorldPosition(self->puffs[i].effect);
            if (!(__builtin_fabsf(Y(p) - self->puffs[i].floorHeight) < 1e-7f)) {
                self->puffs[i].velocity.y += dt * -9.8f;
                p += self->puffs[i].velocity * dt;
                if (Y(p) < self->puffs[i].floorHeight) SetY(p, self->puffs[i].floorHeight);
                Emitter__SetWorldPosition(self->puffs[i].effect, &p);
            }
            self->puffs[i].life -= dt;
            if (self->puffs[i].life <= 0.0f) {
                KillEmitter(self->puffs[i].effect);
                self->puffs[i].effect = 0;
                live--;
                ParticleEffect__Spawn("BoomDustExp", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                self->splashPos = p;
                self->splashSoundTime = 0.5f;
                if (self->splashSound == 0) PlayLoop("barrel_fuse_loop", &self->splashPos, 0, &self->splashSound, 0.5f, 0.0f);
                if (self->puffs[i].target) {
                    Vec3f d = p - self->puffs[i].target->pos;
                    if (LenSqXZ(d) < 0.4f * 0.4f) CExploder__Break(self->puffs[i].target, &zeroVector);
                }
                if (self->breaksTarget) {
                    S32 type = ACTOR_BOOMDUSTPILE;
                    CActor* pile;
                    {
                        Vec3f center = p;
                        pile = FindNearestSimple(&type, 1, &center, 0);
                    }
                    if (pile && (pile->ts->flags & kInstanceHidden) == 0) {
                        Vec3f d = p - pile->pos;
                        if (LenSq(d) < 1.0f) CExploder__Break(pile, &zeroVector);
                    }
                }
            }
        }
        self->puffsActive = live != 0;
    }
    if (self->splashSound) {
        self->splashSoundTime -= dt;
        if (self->splashSoundTime < 0.0f) SfxLoop__Stop(&self->splashSound);
    }
}
}

// 0xFD removes the barrel. 0x15F makes the collision box of the avatar longer in front, 0x15E takes that back.
void AvatarRoamBoomDust::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((unsigned)(U16)id) {
    case EVENT_ACTOR_REMOVED:
        if (sender != carried) break;
        goto drop;
    case 0xFD:
        if (carried) CActor__MarkForDeath(carried, 0.0f);
    drop:
        carried = 0;
        AvatarModeRoam__StartStandard(mode);
        break;
    case 0x15E:
        ResetFront(avatar->tuning);
        avatar->tuning.minExtents = &avatar->tuning.minCollision;
        break;
    case 0x15F:
        avatar->tuning.minCollisionNow.front = 1.1f;
        avatar->tuning.minExtents = &avatar->tuning.minCollisionNow;
        break;
    }
}

extern "C" {
// The barrel that the avatar can lift: within 0.25 units in height, 1 unit away and 45 degrees of where it looks. 0 for none.
CActor* AvatarRoamBoomDust__FindBarrel(CAvatar* avatar)
{
    if (!(avatar->nearbyKinds & 4)) return 0;
    int n = avatar->nearby.count;
    for (int i = 0; i < n; i++) {
        CSimple* o = (CSimple*)avatar->nearby[i];
        if (IsType(o, kClass_Exploder) && o->actorType == ACTOR_EXPLODINGBARREL) {
            Vec3f d = o->pos - avatar->Pos();
            if (__builtin_fabsf(Y(d)) > 0.25f) continue;
            if (d.x * d.x + Z(d) * Z(d) > 1.0f) continue;
            float angle = WrapPi(avatar->yaw - Atan2(d.x, Z(d)));
            if (__builtin_fabsf(angle) <= Rad(45.0f)) return o;
        }
    }
    return 0;
}

// Breaks the barrel and ends the state, when the avatar is hit.
void AvatarRoamBoomDust__BreakBarrel(AvatarRoamBoomDust* self)
{
    CActor* barrel = self->carried;
    if (barrel) {
        self->carried = 0;
        CExploder__Break(barrel, &zeroVector);
    }
    AvatarModeRoam__StartStandard(self->mode);
}

// Adds a puff to the trail, at the bone "main" of the barrel. It moves slowly backwards, or forwards during the throw. If all
// 32 are in use it does nothing, or replaces the first one with force.
void AvatarRoamBoomDust__SpawnPuff(AvatarRoamBoomDust* self, int force)
{
    int i = 0;
    while (i < 32 && self->puffs[i].effect != 0) i++;
    if (i == 32) {
        if (force == 0) return;
        KillEmitter(self->puffs[0].effect);
        self->puffs[0].effect = 0;
        i = 0;
    }
    Vec3f p = CActor__GetBonePos(self->carried, self->bone);
    self->puffs[i].effect = CreateEmitter("BoomDustTrail", &p, 0, 0, 0, 0, 1, 0, -1);
    if (self->puffs[i].effect != 0) {
        self->puffs[i].target = self->carried;
        self->puffs[i].life = self->charge;
        float speed = -0.1f;
        self->puffs[i].velocity = self->avatar->rot.Fwd();
        if (CurrentAnimation(self->avatar) == ANIM_CARRY_THROW) speed = 1.0f;
        self->puffs[i].velocity *= speed;
        SetY(self->puffs[i].velocity, -0.2f);
        self->puffs[i].floorHeight = self->avatar->pos.y;
        self->puffsActive = 1;
    }
}

// The barrel is gone: its puffs forget it.
void AvatarRoamBoomDust__ForgetBarrel(AvatarRoamBoomDust* self, CActor* barrel)
{
    for (int i = 0; i < 32; i++)
        if (self->puffs[i].target == barrel) self->puffs[i].target = 0;
}

// Button handler: throws the barrel.
void AvatarRoamBoomDust__Throw(AvatarRoamBoomDust* self)
{
    if (self->carried) {
        CAvatar__StartAnimation(self->avatar, ANIM_CARRY_THROW, 0, 0, 0, 1);
        CActor__StartAnimation(self->carried, ANIM_BARREL_THROW, 0, 0, 0);
        self->unk_4CC = 0.0f;
    } else {
        AvatarModeRoam__StartStandard(self->mode);
    }
}
}
