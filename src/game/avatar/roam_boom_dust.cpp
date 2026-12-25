// AvatarRoamBoomDust: the avatar lifts an exploding barrel, carries it and throws it. A barrel can leave a trail of boom dust,
// which burns down like a fuse: where a puff goes off it breaks the barrel and, if the barrel asks for it, a pile of boom dust.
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
extern Vec3f lbl_803D613C;              // zero
extern S32 lbl_80405F88;                // random seed
int CreateEmitter(const char* name, Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillEmitter(int emitter) asm("ParticleEmitter__Kill");
int PlayLoop(const char* name, Vec3f* pos, int, S32* handle, float volume, float pitch) asm("Sound__Play3DWithVolumePitch");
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
// The animations of the barrel that go with them. Bit 0 of its script flags is set at the moment of the throw.
enum {
    ANIM_BARREL_WALK = 0x100,
    ANIM_BARREL_STAND = 0x200,
    ANIM_BARREL_LIFT = 0x300,
    ANIM_BARREL_THROW = 0x400
};

// Events of this state (EventId).
enum {
    kEventBarrelLifted = 0xDE,          // to the barrel
    kEventBarrelThrown = 0xDF,
    kEventRemoveBarrel = 0xFD,
    kEventNormalBox = 0x15E,            // the collision box of the avatar as usual
    kEventLongBox = 0x15F               // longer in front
};

enum { MAX_PUFFS = 32 };                // elements of AvatarRoamBoomDust::puffs
enum { BARREL_THROWN = 0x1 };           // ts_Actor::scriptFlags of the barrel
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
    CProtagonist__DisableCollision((CProtagonist*)carried);
    carried->ts->state |= kNoReceiveShadows;
    carried->ts->scriptFlags &= ~(U32)BARREL_THROWN;
    carried->deathEvents |= EVENT_TO_AVATARS;
    CAvatar__SetInputMap(avatar, &inputs);
    mode->speedMode = AVATAR_SPEED_FALL_WITH_GROUND;
    mode->yawMode = AVATAR_YAW_NO_RATE;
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
    leavesTrail = ts_GetVarInt(carried->ts, TS_THREAD_AI, "bBoomdustTrail") ? 1 : 0;
    CActor__GetBoneMatrix(carried, "main", &bone);
    nextPuffTime = 2.0f;
    puffLife = 1.5f;
    breaksPiles = ts_GetVarInt(carried->ts, TS_THREAD_AI, "bCheckForBoomdustPiles") ? 1 : 0;
    longBox = 0;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | kEventBarrelLifted, 0, avatar,
        (EventHandler*)(CSimple*)(CActor*)carried);
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0xFB, 0, 0, 0);
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Sheep);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
}

// A barrel that is still carried breaks.
void AvatarRoamBoomDust::End()
{
    CActor* barrel = carried;
    if (barrel) {
        carried = 0;
        CExploder__Break((CExploder*)barrel, lbl_803D613C);
    }
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0xFC, 0, 0, 0);
    CGameMgr__ShowHint(&gGame->hints, 0, 0.0f, 0);
    ResetFront(avatar->tuning);
    avatar->tuning.minExtents = &avatar->tuning.minCollision;
}

// Keeps the barrel on the avatar, changes between walking and standing with the stick, and lets the barrel go when it is
// thrown. The life of new puffs falls by a quarter per second, or rises while juju power is used.
void AvatarRoamBoomDust::Think()
{
    if (carried) {
        if ((carried->ts->scriptFlags & BARREL_THROWN) == 0) carried->ts->players[0].frame = avatar->ts->players[0].frame;
        carried->pos = avatar->pos;
        CSimple__SetAngleY((CSimple*)carried, avatar->yaw);
    }
    if (longBox == 0 && CurrentAnimation(avatar) != ANIM_CARRY_LIFT) {
        avatar->tuning.minCollisionNow.front = 1.1f;
        avatar->tuning.minExtents = &avatar->tuning.minCollisionNow;
        CGameMgr__ShowHint(&gGame->hints, 7, 3.0f, 0);
        longBox = 1;
    }
    if (leavesTrail) {
        float rate = -0.25f;
        if (AvatarInventory__WantsPower(avatar->inventory) && HasMoveJuju(avatar)) rate = 0.25f;
        puffLife += rate * gTime.dt;
        puffLife = Max(puffLife, 0.0f);
        puffLife = Min(puffLife, 3.0f);
    }
    switch (avatar->ts->threads[TS_THREAD_ANIM]->label) {
    case ANIM_CARRY_START:
        mode->speedMode = AVATAR_SPEED_FALL_WITH_GROUND;
        mode->yawMode = AVATAR_YAW_NO_RATE;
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
        mode->speedMode = AVATAR_SPEED_FALL;
        mode->yawMode = AVATAR_YAW_FIXED;
        break;
    case ANIM_CARRY_THROW: {
        int force = 1;
        mode->speedMode = AVATAR_SPEED_FALL;
        mode->yawMode = AVATAR_YAW_FIXED;
        if (carried && (carried->ts->scriptFlags & BARREL_THROWN)) {
            Vec3f forward = avatar->rot.Fwd();
            Vec3f p = avatar->pos + forward * 0.6f;
            carried->pos = p;
            ZeroVec(carried->vel);
            CProtagonist__EnableCollision((CProtagonist*)carried);
            carried->ts->state &= 0x7f;   // without kNoReceiveShadows
            CQueryXZ query;
            query.includeMask = kLayerC0000000;
            query.Above(carried->pos, 0.25f);
            if (CastQuery(&query)) {
                if (carried->pos.y - 0.1f < query.end.y) {
                    int surfaceType = AvatarRoamTuning__GetFootEffect(&mode->tuning, mode->surface);
                    AvatarModeRoam__PlayLandSound(mode, surfaceType, 0.5f);
                }
            }
            CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | kEventBarrelThrown, 0, avatar,
                (EventHandler*)(CSimple*)(CActor*)carried);
            if (leavesTrail) AvatarRoamBoomDust__SpawnPuff(this, force);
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

// Drops a puff of the trail every 0.05 to 0.2 seconds, 0.1 during the throw.
void AvatarRoamBoomDust::AfterSteps()
{
    if (carried && leavesTrail) {
        nextPuffTime -= gTime.dt;
        if (nextPuffTime <= 0.0f) {
            AvatarRoamBoomDust__SpawnPuff(this, 0);
            nextPuffTime = RandRange(&lbl_80405F88, 0.05f, 0.2f);
            if (CurrentAnimation(avatar) == ANIM_CARRY_THROW) nextPuffTime = 0.1f;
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
        for (int i = 0; i < MAX_PUFFS; i++) {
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
                self->fuseSoundPos = p;
                self->fuseSoundTime = 0.5f;
                if (self->fuseSound == 0) PlayLoop("barrel_fuse_loop", &self->fuseSoundPos, 0, &self->fuseSound, 0.5f, 0.0f);
                if (self->puffs[i].barrel) {
                    Vec3f d = p - self->puffs[i].barrel->pos;
                    if (LenSqXZ(d) < 0.4f * 0.4f) CExploder__Break((CExploder*)self->puffs[i].barrel, lbl_803D613C);
                }
                if (self->breaksPiles) {
                    S32 type = ACTOR_BOOMDUSTPILE;
                    CActor* pile;
                    {
                        Vec3f center = p;
                        pile = CActorMgr__FindNearestOfTypesToPoint(&type, 1, &center, 0);
                    }
                    if (pile && (pile->ts->flags & kInstanceHidden) == 0) {
                        Vec3f d = p - pile->pos;
                        if (LenSq(d) < 1.0f) CExploder__Break((CExploder*)pile, lbl_803D613C);
                    }
                }
            }
        }
        self->puffsActive = live != 0;
    }
    if (self->fuseSound) {
        self->fuseSoundTime -= dt;
        if (self->fuseSoundTime < 0.0f) SfxLoop__Stop(&self->fuseSound);
    }
}
}

void AvatarRoamBoomDust::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((unsigned)(U16)id) {
    case EVENT_ACTOR_REMOVED:
        if (sender != carried) break;
        goto drop;
    case kEventRemoveBarrel:
        if (carried) CActor__MarkForDeath(carried, 0.0f);
    drop:
        carried = 0;
        AvatarModeRoam__StartStandard(mode);
        break;
    case kEventNormalBox:
        ResetFront(avatar->tuning);
        avatar->tuning.minExtents = &avatar->tuning.minCollision;
        break;
    case kEventLongBox:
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
        CExploder__Break((CExploder*)barrel, lbl_803D613C);
    }
    AvatarModeRoam__StartStandard(self->mode);
}

// Adds a puff to the trail, at the bone "main" of the barrel. It moves slowly backwards, or forwards during the throw. If all
// 32 are in use it does nothing, or replaces the first one with force.
void AvatarRoamBoomDust__SpawnPuff(AvatarRoamBoomDust* self, int force)
{
    int i = 0;
    while (i < MAX_PUFFS && self->puffs[i].effect != 0) i++;
    if (i == MAX_PUFFS) {
        if (force == 0) return;
        KillEmitter(self->puffs[0].effect);
        self->puffs[0].effect = 0;
        i = 0;
    }
    Vec3f p = CActor__GetBonePos(self->carried, self->bone);
    self->puffs[i].effect = CreateEmitter("BoomDustTrail", &p, 0, 0, 0, 0, 1, 0, -1);
    if (self->puffs[i].effect != 0) {
        self->puffs[i].barrel = self->carried;
        self->puffs[i].life = self->puffLife;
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
    for (int i = 0; i < MAX_PUFFS; i++)
        if (self->puffs[i].barrel == barrel) self->puffs[i].barrel = 0;
}

// X: throws the barrel.
void AvatarRoamBoomDust__Throw(AvatarRoamBoomDust* self)
{
    if (self->carried) {
        CAvatar__StartAnimation(self->avatar, ANIM_CARRY_THROW, 0, 0, 0, 1);
        CActor__StartAnimation(self->carried, ANIM_BARREL_THROW, 0, 0, 0);
        self->nextPuffTime = 0.0f;
    } else {
        AvatarModeRoam__StartStandard(self->mode);
    }
}
}
