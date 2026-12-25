// Script natives of the fighters: selecting a weapon, and firing it straight or in an arc at actors, points and spreads.
//
// The natives that fire only store the target and the power in the fighter; the shot leaves in its next update
// (CFighter__FireWeapon: fighter, target or 0, whether to lob, power). The power is a factor of the
// speed of the weapon.
#define OWNS_800134DC
#include "game/functions.h"
#include "game/actor.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/weapons.h"

enum { kFireStraight = 0, kLob = 1 };

// Distance of the point that a spread aims at.
#define SPREAD_DISTANCE 50.0f

// What the breath of the dragon sends (descriptive name).
struct DragonBreathEvent {
    Vec3f pos;
    char unk_C[0xC];
    F32 range;                      // 0x18
};
OFFSET_CHECK(DragonBreathEvent, range, 0x18);

extern "C" {
extern S32 lbl_80405F88;            // random seed

void Fighter__AddWeapon(ts_Actor* ts, int thread) {
    int type = ts_PopInt(ts, thread);
    CFighter__AddWeapon(ts->actorInfo.actor, type);
}

void Fighter__SelectWeapon(ts_Actor* ts, int thread) {
    int type = ts_PopInt(ts, thread);
    CFighter__SelectWeapon(ts->actorInfo.actor, type);
}

void Fighter__EnableWeapon(ts_Actor* ts, int thread) {
    int enable = ts_PopInt(ts, thread) != 0;
    CFighter__EnableWeapon(ts->actorInfo.actor, enable);
}

// Arguments: target, power, whether to aim ahead of a moving target. The time of flight is taken as distance / power.
void Fighter__FireWeapon(ts_Actor* ts, int thread) {
    CProtagonist* target = (CProtagonist*)ts_PopInt(ts, thread);
    float power = ts_PopFloat(ts, thread);
    int lead = ts_PopInt(ts, thread) ? 1 : 0;
    CProtagonist* self = (CProtagonist*)ts->actorInfo.actor;
    if (target) {
        Vec3f point = target->box.Pos();
        Vec3f& aim = point;
        if (lead) {
            float time = (self->box.Pos() - aim).Length() / power;
            aim += target->vel * time;
        }
        CFighter__FireWeapon(self, &aim, kFireStraight, power);
    } else {
        CFighter__FireWeapon(self, 0, kFireStraight, power);
    }
}

// Arguments: target, power, largest error of the direction in degrees.
void Fighter__FireWeaponInAccurately(ts_Actor* ts, int thread) {
    CProtagonist* target = (CProtagonist*)ts_PopActor(ts, thread, 1);
    float power = ts_PopFloat(ts, thread);
    float error = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    if (target) {
        Vec3f point = target->box.Pos();
        Vec3f& aim = point;
        Vec3f d;
        d = aim - self->pos;
        float angle = Rad(RandRange(&lbl_80405F88, -error, error));
        Mtx33 turn;
        turn.SetRotY(angle);
        d = d * turn;
        aim = self->pos + d;
        CFighter__FireWeapon(self, &aim, kFireStraight, power);
    } else {
        CFighter__FireWeapon(self, 0, kFireStraight, power);
    }
}

// Arguments: x, y, z, power.
void Fighter__FireWeaponAtTarget(ts_Actor* ts, int thread) {
    Vec3f point;
    Vec3f& aim = point;
    aim.x = ts_PopFloat(ts, thread);
    aim.y = ts_PopFloat(ts, thread);
    aim.z = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    CFighter__FireWeapon(ts->actorInfo.actor, &aim, kFireStraight, power);
}

// Arguments: target, power.
void Fighter__LobWeapon(ts_Actor* ts, int thread) {
    CProtagonist* target = (CProtagonist*)ts_PopActor(ts, thread, 0);
    float power = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    if (target) CFighter__FireWeapon(self, target->box.pos, kLob, power);
    else CFighter__FireWeapon(self, 0, kLob, power);
}

// Arguments: target, power, largest error of the direction. Unlike in Fighter__FireWeaponInAccurately the error is in radians.
void Fighter__LobWeaponInAccurately(ts_Actor* ts, int thread) {
    CProtagonist* target = (CProtagonist*)ts_PopActor(ts, thread, 0);
    float power = ts_PopFloat(ts, thread);
    float error = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    if (target) {
        Vec3f point = target->box.Pos();
        Vec3f& aim = point;
        Vec3f d;
        d = aim - self->pos;
        float angle = RandRange(&lbl_80405F88, -error, error);
        Mtx33 turn;
        turn.SetRotY(angle);
        d = d * turn;
        aim = self->pos + d;
        CFighter__FireWeapon(self, &aim, kLob, power);
    } else {
        CFighter__FireWeapon(self, 0, kLob, power);
    }
}

// Arguments: x, y, z, power.
void Fighter__LobWeaponAtTarget(ts_Actor* ts, int thread) {
    Vec3f point;
    Vec3f& aim = point;
    aim.x = ts_PopFloat(ts, thread);
    aim.y = ts_PopFloat(ts, thread);
    aim.z = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    CFighter__FireWeapon(ts->actorInfo.actor, &aim, kLob, power);
}

// One shot of a fan. Arguments: number of the shot, width of a step, power. The shot goes forward and level,
// turned sideways by number * width.
void Fighter__FireWeaponSpread(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int number = ts_PopInt(ts, thread);
    float width = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Vec3f pos = self->pos;
    Vec3f dir = self->rot.Fwd();
    SetY(dir, 0.0f);
    dir.Normalize();
    Vec3f side = Cross(dir, up);
    dir = dir + side * width * (float)number;
    Vec3f aim = pos + dir * SPREAD_DISTANCE;
    CFighter__FireWeapon(self, &aim, kFireStraight, power);
}

// Arguments: target, power, largest error on each axis.
void Fighter__FireWeaponRandomCube(ts_Actor* ts, int thread) {
    CProtagonist* target = (CProtagonist*)ts_PopActor(ts, thread, 1);
    float power = ts_PopFloat(ts, thread);
    float error = ts_PopFloat(ts, thread);
    CActor* self = ts->actorInfo.actor;
    if (target) {
        Vec3f point = target->box.Pos();
        Vec3f& aim = point;
        if (error != 0.0f) {
            float x = RandRange(&lbl_80405F88, -error, error);
            float y = RandRange(&lbl_80405F88, -error, error);
            float z = RandRange(&lbl_80405F88, -error, error);
            Vec3f offset(x, y, z);
            aim += offset;
        }
        CFighter__FireWeapon(self, &aim, kFireStraight, power);
    } else {
        CFighter__FireWeapon(self, 0, kFireStraight, power);
    }
}

// Pushes whether a weapon is selected.
void Fighter__WeaponSelected(ts_Actor* ts, int thread) {
    CFighter* self = (CFighter*)ts->actorInfo.actor;
    ts_PushInt(ts, thread, WeaponInventory__GetCurrent(&self->weapons, 1) ? 1 : 0);
}

// This and the next four set CFighter::weaponPart, the place that shots leave from. The argument is 0 for bone 0.
void Fighter__SetWeaponHand(ts_Actor* ts, int thread) {
    int hand = ts_PopInt(ts, thread) != 0;
    CFighter__SetWeaponHand(ts->actorInfo.actor, hand);
}

void Fighter__SetWeaponMouth(ts_Actor* ts, int thread) { CFighter__SetWeaponMouth((int)ts->actorInfo.actor); }

void Fighter__SetWeaponJaw(ts_Actor* ts, int thread) { CFighter__SetWeaponJaw((int)ts->actorInfo.actor); }

void Fighter__SetWeaponHead(ts_Actor* ts, int thread) { CFighter__SetWeaponHead((int)ts->actorInfo.actor); }

void Fighter__SetWeaponSrlacTenticle(ts_Actor* ts, int thread) { CFighter__SetWeaponSrlacTenticle((int)ts->actorInfo.actor); }

// One shot of a row beside the target. Arguments: target, number of the shot, width of a step, power.
// The row runs along the side axis of the target.
void Fighter__LobWeaponSpreadAtTarget(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    CActor* target = ts_PopActor(ts, thread, 0);
    int number = ts_PopInt(ts, thread);
    float width = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Vec3f pos = target->pos;
    Vec3f dir = target->rot.Fwd();
    SetY(dir, 0.0f);
    dir.Normalize();
    Vec3f side = Cross(dir, up);
    dir = side * width * (float)number;
    Vec3f aim = pos + dir;
    CFighter__FireWeapon(self, &aim, kLob, power);
}

// One shot of a fan by its angle. Arguments: angle to the own heading in degrees, power, height added to the own position.
void Fighter__FireWeaponSpreadArc(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    float angle = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    float height = ts_PopFloat(ts, thread);
    Vec3f pos = self->pos;
    AddY(pos, height);
    Mtx33 rot = self->rot;
    rot.RotateY(Rad(angle));
    Vec3f dir = rot.Fwd();
    SetY(dir, 0.0f);
    dir.Normalize();
    Vec3f aim = pos + dir * SPREAD_DISTANCE;
    CFighter__FireWeapon(self, &aim, kFireStraight, power);
}

// The argument is the TargetSearch of an event: the piranha offers itself as the target.
void Fighter__PiranhaSearchForPrey(ts_Actor* ts, int thread) {
    CFighter* self = (CFighter*)ts->actorInfo.actor;
    void* search = (void*)ts_PopInt(ts, thread);
    if (self->numPiranhas < self->maxPiranhas) TargetSearch__Consider(search, self);
}

// Pushes whether the breath of the argument, a DragonBreathEvent, reaches the fighter. The original compares the squared
// distance with a range that is not squared.
void Fighter__DragonBreathHit(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    DragonBreathEvent* breath = (DragonBreathEvent*)ts_PopInt(ts, thread);
    Vec3f pos = self->pos;
    SetY(pos, 0.0f);
    Vec3f from = breath->pos;
    SetY(from, 0.0f);
    Vec3f d = Self(pos) - from;
    ts_PushInt(ts, thread, LenSq(d) < breath->range + 0.5f);
}
}
