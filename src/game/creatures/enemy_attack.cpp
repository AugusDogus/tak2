// The attack state of each kind of enemy, and the state after an attack that some kinds have.
#include "game/functions.h"
#include "game/enemy.h"
#include "game/model.h"

// Squared distances of the target.
const float kFollowDistSq = 150.0f;     // beyond it an enemy becomes idle after an attack, below it approaches again
const float kLostDistSq = 1000000.0f;   // beyond it a puffer gives up

extern "C" {
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
}

// Turns to the target within this time, at once for 0.
static inline void FaceTarget(CEnemy* self, float seconds)
{
    self->wantedYaw = self->targetYaw;
    self->turnTime = seconds;
    self->turnAbsolute = 1;
    self->turnOn = 1;
}

extern "C" {
// Attack state: one step for the kind of the enemy.
void CEnemy__UpdateAttack(CEnemy* self)
{
    Vec3f unused;                   // not used, only takes room in the stack frame
    switch (self->kind) {
    case ENEMY_WARRIOR: CEnemy__AttackWarrior(self); break;
    case ENEMY_GRUNT: CEnemy__AttackGrunt(self); break;
    case ENEMY_SHAMAN: CEnemy__AttackShaman(self); break;
    case ENEMY_IMP: CEnemy__AttackImp(self); break;
    case ENEMY_OCTOPUS: CEnemy__AttackOctopus(self); break;
    case ENEMY_SPIDER: CEnemy__AttackSpider(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__AttackSpiderAng(self); break;
    case ENEMY_ANGLER: CEnemy__AttackAngler(self); break;
    case ENEMY_PUFFER: CEnemy__AttackPuffer(self); break;
    case ENEMY_STALKER: CEnemy__AttackStalker(self); break;
    case ENEMY_SPAWNER: CEnemy__AttackSpawner(self); break;
    case ENEMY_HAPPY: CEnemy__AttackHappy(self); break;
    }
}

// Happy: attacks in the direction of its aim for 4 seconds with the setting bHappyAttacks, 3 seconds without. In the second
// case the partner is a power tower: it repeats the attack until the script variable numGunkHit of the tower is negative.
void CEnemy__AttackHappy(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart: {
        if (self->teleportPoints) self->busyUntil = gTime.time + 4.0f;
        else self->busyUntil = gTime.time + 3.0f;
        CEnemy__TurnToward(self, self->aim);
        self->turnOn = 1;
        self->turnAbsolute = 1;
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.1f;
        CActor__StartAnimation(self, 0x200, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    }
    case 1:
        if (self->teleportPoints) {
            if (self->busyUntil < gTime.time) CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        } else if (self->partner && self->partner->actorType == ACTOR_POWERTOWER) {
            if (ts_GetVarInt(self->partner->ts, TS_THREAD_AI, "numGunkHit") < 0) {
                CEnemy__SetState(self, ENEMY_STATE_DEAD);
                self->patrol = 0;
            } else if (self->busyUntil < gTime.time) {
                CEnemy__SetPhase(self, kPhaseStart);
            }
        } else {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    case 2:
        break;
    }
}

// Spawner: like the octopus, but it does no damage and gives up as soon as the target is out of its attack range.
void CEnemy__AttackSpawner(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStop:
        break;
    case kPhaseStart:
        self->turnAbsolute = 1;
        self->event = 0;
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->wantedSpeed = 10.0f;
        self->turnOn = 1;
        self->busyUntil = gTime.prevTime + 2.0f;
        self->keepMoving = 1;
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq > self->attackRangeSq || self->busyUntil < gTime.prevTime) {
            self->keepMoving = 0;
            CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        }
        if (self->event) {
            CAvatar* avatar = TargetAvatar(self);
            self->event = 0;
            Sfx__Play3DAtPos("spawner_hit_tak", &self->CActor::pos, 0);
            Vec3f to;
            ZeroVec(to);
            to.x = -8.0f;
            SetY(to, 1.0f);
            to = to * self->rot;
            to = to + self->goal;
            CAvatar__JumpToAboveGoal(avatar, &to, Y(to) + 1.0f);
            CAvatar__JumpToAboveBoth(avatar, &to, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    }
}

// Stalker: swings (animation 0x600) at a target within 2 units, otherwise strikes from farther away (0x500). When the
// target is dead it becomes visible again.
void CEnemy__AttackStalker(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        RemoveEffect(self->effects[0]);
        self->turnTime = 0.05f;
        self->wantedYaw = self->targetYaw;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->targetDistSq > 4.0f) {
            self->weaponPart = kPartHandRight;
            CActor__StartAnimation(self, 0x500, 1, 0, 0);
        } else {
            self->weaponPart = kPartJaw;
            CFighter__SelectWeapon(self, kWeaponClaws);
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
        }
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        FaceTarget(self, 0.05f);
        CEnemy__StopWeapon(self);
        if (TargetAvatar(self)->health <= 0.0f) {
            if (self->phasingState) CEnemy__StartPhasing(self, ENEMY_OPAQUE);
            CEnemy__SetPhase(self, kPhaseEnd);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            CEnemy__SetPhase(self, kPhaseStart);
            break;
        } else if (self->targetDistSq > kFollowDistSq) {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        } else {
            CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        }
        if (CurrentAnim(self) == 0x600) WaitForAnimation(self);
        break;
    case kPhaseEnd:
        CActor__StartAnimation(self, 0xC00, 0, 0, 0);
        if (TargetAvatar(self)->health > 0.0f) {
            if (self->targetDistSq > kFollowDistSq) CEnemy__SetState(self, ENEMY_STATE_IDLE);
            else CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        }
        break;
    }
}

// Puffer: drops onto the head of the player and holds it, unless the player already has something in CAvatar::held; the head
// shrinks to a tenth. Near the ground without a catch it goes on to the state after the attack, which takes it up again.
void CEnemy__AttackPuffer(CEnemy* self)
{
    if (self->targetDistSq > kLostDistSq) {
        if (self->envActiveLocked) self->envActiveLocked = 0;
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        return;
    }
    int head = CActor__GetBoneMatrixAlt(self->target, "head");
    self->aim = BoneWorldPosition(self->target, head);
    Vec3f d = self->aim - self->Pos();
    Vec3f v = d;
    float dy = Y(d);
    SetY(d, 0.0f);
    // Towards the head while it is above it and within 0.8 of its axis, otherwise straight down.
    if (dy <= 0.0f && LenSq(d) < 0.64000005f) {
        v.Normalize();
        v *= 20.0f;
        SetVel(self, v);
    } else {
        ZeroVec(v);
        SetY(v, -20.0f);
        SetVel(self, v);
    }
    switch (self->statePhase) {
    case kPhaseStop:
        break;
    case kPhaseStart:
        self->effects[0] = CreateEmitter("PufferTrail", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
        CEnemy__SetBox(self, 1.0f, 0.25f, 1.0f, -100.0f);
        CSimple__SetRotVelY(self, 0.0f);
        CEnemy__SetPhase(self, kPhaseRun);
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(self);
        break;
    case kPhaseRun:
        if (DistSq(self->CActor::pos, self->aim) < 0.1f) {
            if (TargetAvatar(self)->held == 0) {
                if ((S16)ts_GetCurrentScript((char*)(ts_Actor*)self->target->ts, 0) == 0x4400) {
                    ZeroVec(v);
                    SetY(v, -20.0f);
                    SetVel(self, v);
                    break;
                }
                ZeroVec(v);
                SetVel(self, v);
                if (self->effects[0]) KillEmitter(self->effects[0]);
                self->weaponPart = kPartJaw;
                CFighter__EnableWeapon(self, 1);
                CActor__StartAnimation(self, 0x500, 0, 0, 0);
                self->trails[0] = (void*)Attacher__AttachActorToBone(self, self->target, (Bone*)CActor__GetBoneById(self, head), 1, 0.0f, 0.0f);
                Attacher__UseEulerRotation((unsigned)PORT_ADDR(self->trails[0]));
                TargetAvatar(self)->headScale = 0.1f;
                TargetAvatar(self)->headScaleRest = 0.1f;
                TargetAvatar(self)->unk_6374 = 0;
                TargetAvatar(self)->held = self;
                self->holding = 1;
                SceneMgr__ReattachInstance(self->ts, 0);
                ZeroVec(v);
                SetVel(self, v);
                CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, -100.0f);
                CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
                if (self->envActiveLocked) self->envActiveLocked = 0;
                break;
            }
        }
        if (CActor__GetHeightAboveGround(self) > 0.1f) break;
        ZeroVec(v);
        SetVel(self, v);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        CEnemy__SetState(self, ENEMY_STATE_AFTER_ATTACK);
        if (self->envActiveLocked) self->envActiveLocked = 0;
        break;
    }
}

// Angler.
void CEnemy__AttackAngler(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedYaw = self->targetYaw;
        self->weaponPart = kPartHandLeft;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        CActor__StartAnimation(self, 0xB00, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseStop:
        break;
    case kPhaseRun:
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) CEnemy__SetPhase(self, kPhaseStart);
        else if (self->targetDistSq > kFollowDistSq) CEnemy__SetState(self, ENEMY_STATE_IDLE);
        else CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        break;
    }
}

// Spider of the kind ENEMY_SPIDER_ANG.
void CEnemy__AttackSpiderAng(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        FaceTarget(self, 0.0f);
        CActor__StartAnimation(self, 0x200, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    case kPhaseEnd:
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) CEnemy__SetPhase(self, kPhaseStart);
        else if (self->targetDistSq > kFollowDistSq) CEnemy__SetState(self, ENEMY_STATE_IDLE);
        else CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        break;
    }
}

// Spider: weaponPart is 1 up to frame 14 of the animation and 0 after it.
void CEnemy__AttackSpider(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        FaceTarget(self, 0.0f);
        CActor__StartAnimation(self, 0x200, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (AnimationFrame(&self->ts->players[0]) > 14) {
            if (AnimationFrame(&self->ts->players[0]) > 33) {
                CEnemy__SetPhase(self, kPhaseEnd);
                WaitForAnimation(self);
            }
            self->weaponPart = kPartHandLeft;
        } else {
            self->weaponPart = kPartHandRight;
        }
        break;
    case kPhaseEnd:
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) CEnemy__SetPhase(self, kPhaseStart);
        else CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        break;
    }
}

// Octopus: has 2 seconds to hit the player (CEnemy::event). A hit takes 0.1 of the health and makes the player jump to a
// point 8 units to the side.
void CEnemy__AttackOctopus(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStop:
        break;
    case kPhaseStart:
        self->turnAbsolute = 1;
        self->event = 0;
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->wantedSpeed = 10.0f;
        self->turnOn = 1;
        self->busyUntil = gTime.prevTime + 2.0f;
        self->keepMoving = 1;
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq > self->attackRangeSq + 25.0f || self->busyUntil < gTime.prevTime) {
            self->keepMoving = 0;
            CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        }
        if (self->event == 1) {
            CAvatar* avatar = TargetAvatar(self);
            self->event = 0;
            Sfx__Play3DAtPos("octopus_hit_tak", &self->CActor::pos, 0);
            CAvatar__AdjustHealth(avatar, -0.1f);
            Vec3f to;
            ZeroVec(to);
            to.x = -8.0f;
            SetY(to, 1.0f);
            to = to * self->rot;
            to = to + self->goal;
            CAvatar__JumpToAboveGoal(avatar, &to, Y(to) + 1.0f);
            CAvatar__JumpToAboveBoth(avatar, &to, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
            if (self->vel.y > 0.1f) self->gravity = -9.0f;
        }
        break;
    }
}

// Shaman: teleports away from a target within 4 units if it can and then attacks from there. Between two attacks it looks
// for a dead member of its group to help.
void CEnemy__AttackShaman(CEnemy* self)
{
    if (self->teleportPoints && self->targetDistSq < 16.0f) {
        self->event = ENEMY_STATE_ATTACK;
        CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
        return;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart: {
        FaceTarget(self, 0.05f);
        CEnemy__TurnToward(self, self->goal);
        AddY(self->aim, 1.0f);
        CActor__StartAnimation(self, 0x900, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    }
    case 2:
        break;
    case 1: {
        if (TargetAvatar(self)->health <= 0.0f) {
            CActor__StartAnimation(self, 0xC00, 0, 0, 0);
            return;
        }
        CEnemy* dead;
        if (self->group) dead = EnemyGroup__FindNearestInState(self->group, self, ENEMY_STATE_DEAD);
        else dead = 0;
        if (dead && dead->statePhase == kPhaseEnd) {
            self->partner = dead;
            CEnemy__SetState(self, ENEMY_STATE_HELP_PARTNER);
            return;
        }
        if (self->targetDistSq > kFollowDistSq || self->goal.y - self->CActor::pos.y > 5.0f) {
            if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else {
            if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
            CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        }
        break;
    }
    }
}

// Grunt. It sets a new yaw but not turnOn.
void CEnemy__AttackGrunt(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        CActor__StartAnimation(self, 0x500, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseStop:
        break;
    case kPhaseRun:
        if (TargetAvatar(self)->health <= 0.0f) {
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            break;
        }
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        if (self->targetDistSq <= self->attackRangeSq) CEnemy__SetPhase(self, kPhaseStart);
        else CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        break;
    }
}

// Imp: the bone that hits depends on the animation that the script chose.
void CEnemy__AttackImp(CEnemy* self)
{
    switch (CurrentAnim(self)) {
    case 0x900: self->weaponPart = kPartJaw; break;
    case 0xA00: self->weaponPart = kPartFootLeft; break;
    case 0xB00: self->weaponPart = kPartHandLeft; break;
    default: self->weaponPart = kPartJaw; break;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStop:
        break;
    case kPhaseStart:
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        CActor__StartAnimation(self, 0x800, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        if (TargetAvatar(self)->health <= 0.0f) {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            break;
        }
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) CEnemy__SetPhase(self, kPhaseStart);
        else CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        break;
    }
}

// Warrior: swings its club, turns to the target and makes a shock wave where the end of the club hits the ground.
void CEnemy__AttackWarrior(CEnemy* self)
{
    if (self->busy) {
        if (self->armed) CFighter__EnableWeapon(self, 1);
        if (self->event == 1) {
            self->event = 0;
            Sfx__Play3DAtPos("warrior_mace_hit", &self->CActor::pos, 0);
        }
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = 0;
        self->armed = 0;
        if (CurrentAnim(self) == 0xB00) CActor__StartAnimation(self, 0xC00, 1, 0, 0);
        else CActor__StartAnimation(self, 0x800, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun: {
        CEnemy__TurnToward(self, self->goal);
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.2f;
        self->turnAbsolute = 1;
        CActor__StartAnimation(self, 0x900, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    }
    case 5:
        if (CurrentAnim(self) == 0x700) {
            Vec3f at;
            at = CActor__GetBonePos(self, ((Bone*)CActor__GetBoneByName(self, "club3"))->b.id);
            Self(at).y -= 0.25f;
            CEnemy__StopClubTrail(self);
            CEnemy__GroundBlow(self, &at, 2.5f, 1.5f);
            CEnemy__SetState(self, ENEMY_STATE_AFTER_ATTACK);
            WaitForAnimation(self);
        } else {
            CActor__StartAnimation(self, 0x700, 0, 0, 0);
            FaceTarget(self, 0.25f);
            WaitForAnimation(self);
        }
        break;
    }
}

// State after an attack: one step for the kind of the enemy.
void CEnemy__UpdateAfterAttack(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_WARRIOR: CEnemy__AfterAttackWarrior(self); break;
    case ENEMY_OCTOPUS: CEnemy__AfterAttackOctopus(self); break;
    case ENEMY_SPIDER: CEnemy__AfterAttackSpider(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__AfterAttackSpiderAng(self); break;
    case ENEMY_PUFFER: CEnemy__AfterAttackPuffer(self); break;
    }
}

// ENEMY_SPIDER_ANG
void CEnemy__AfterAttackSpiderAng(CEnemy* self) { CEnemy__SetState(self, ENEMY_STATE_IDLE); }

// ENEMY_SPIDER
void CEnemy__AfterAttackSpider(CEnemy* self) { CEnemy__SetState(self, ENEMY_STATE_IDLE); }

// ENEMY_OCTOPUS
void CEnemy__AfterAttackOctopus(CEnemy* self) { CEnemy__SetState(self, ENEMY_STATE_IDLE); }

// Warrior: recovers and throws off one of the creatures that it holds.
void CEnemy__AfterAttackWarrior(CEnemy* self)
{
    Vec3f unused;                   // not used, only takes room in the stack frame
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        CActor__StartAnimation(self, 0x1000, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        CEnemy__ThrowHelper(self);
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Puffer: leaps up from the ground at 16 units per second, slows down by 30 units per second squared, and is alert again a
// second after the leap.
void CEnemy__AfterAttackPuffer(CEnemy* self)
{
    if (self->targetDistSq > kLostDistSq) {
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        return;
    }
    if (self->busy) {
        if (self->statePhase == 3) {
            Vec3f v;
            float y = Y(self->vel) - gTime.dt * 30.0f;
            ZeroVec(v);
            SetY(v, y);
            self->vel = v;
        }
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        CSimple__SetRotVelY(self, 0.0f);
        CActor__StartAnimation(self, 0x800, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun: {
        Vec3f v;
        ZeroVec(v);
        SetY(v, 16.0f);
        self->vel = v;
        CEnemy__SetPhase(self, 3);
        WaitForAnimation(self);
        break;
    }
    case 3:
        CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, -100.0f);
        self->vel = Vec3f(0.0f, 0.0f, 0.0f);
        CEnemy__SetPhase(self, kPhaseEnd);
        self->busyUntil = gTime.time + 1.0f;
        break;
    case 5:
        if (self->busyUntil < gTime.time) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        break;
    }
}
}
