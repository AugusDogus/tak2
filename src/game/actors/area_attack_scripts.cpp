// Script natives for attacks that reach everything around a point: blasts, area attacks, the search for targets, and lightning.
#define OWNS_800134DC
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/missile.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

enum {
    kWeaponLightning = 0x62,        // WeaponDef::type
    kSpecialAttack2D = 0x2D,        // AreaAttackEvent::kind that the victims tell apart
    kMaxLightningTargets = 10
};

// What GetGrenadeInRange, GetGrenadeDist and GetGrenadeYAngle push about a blast.
enum BlastRange {
    BLAST_OUT_OF_RANGE = 0,
    BLAST_IN_RADIUS = 1,
    BLAST_IN_INNER_RADIUS = 2
};

struct LightningTarget {
    CActor* actor;
    F32 distSq;
};

// Atan2 of math/geom.h with the zero in a variable, which gives other code.
static inline float ArcTan(float y, float x) {
    float zero = 0.0f;
    if (x == zero) {
        if (y == zero) return zero;
        if (y > zero) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}

extern "C" {
extern F32 lbl_80406F70;            // pi / 2
extern F32 lbl_80406F8C;            // 180 / pi

CMissile* FireMissile(WeaponDef* def, Mtx33* rot, Vec3f* pos, Vec3f* vel, Vec3f* angVel, CActor* owner, Weapon* weapon,
                      Vec3f* target, int arg) asm("ProjectileWeaponDef__FireMissile");
Weapon* SelectWeapon(WeaponInventory* weapons, int type) asm("WeaponInventory__Select");

// Arguments: x, y, z, radius, power. Sends the blast to every event handler and shakes the camera.
void TriggerGrenadeBlast(ts_Actor* ts, int thread) {
    BlastEvent blast;
    blast.pos.x = ts_PopFloat(ts, thread);
    blast.pos.y = ts_PopFloat(ts, thread);
    blast.pos.z = ts_PopFloat(ts, thread);
    float radius = ts_PopFloat(ts, thread);
    blast.radius = radius;
    blast.innerRadius = radius * 0.5f;
    blast.power = ts_PopFloat(ts, thread);
    blast.knockUp = 1;
    CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST, &blast, ts->actorInfo.actor);
    Vec3f pos = blast.pos;
    CCameraMgr__ShakeFrom(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, gCameraMgr, &pos);
}

// The argument is a BlastEvent. Pushes a BlastRange for the model of the script.
void GetGrenadeInRange(ts_Actor* ts, int thread) {
    BlastEvent* blast = (BlastEvent*)ts_PopInt(ts, thread);
    Vec3f pos;
    pos = ts->mtx.Pos();
    float distance = (blast->pos - pos).Length();
    int range = BLAST_OUT_OF_RANGE;
    if (distance < blast->innerRadius) range = BLAST_IN_INNER_RADIUS;
    else if (distance < blast->radius) range = BLAST_IN_RADIUS;
    ts_PushInt(ts, thread, range);
}

// The argument is a BlastEvent. Pushes the centre of the blast (x, y, z), then the BlastRange.
void GetGrenadeDist(ts_Actor* ts, int thread) {
    BlastEvent* blast = (BlastEvent*)ts_PopInt(ts, thread);
    Vec3f pos;
    pos = ts->mtx.Pos();
    float distance = (blast->pos - pos).Length();
    int range = BLAST_OUT_OF_RANGE;
    if (distance < blast->innerRadius) range = BLAST_IN_INNER_RADIUS;
    else if (distance < blast->radius) range = BLAST_IN_RADIUS;
    Vec3f& center = blast->pos;
    ts_PushFloat(ts, thread, center.x);
    ts_PushFloat(ts, thread, center.y);
    ts_PushFloat(ts, thread, center.z);
    ts_PushInt(ts, thread, range);
}

// The argument is a BlastEvent. Pushes the heading from the model to the blast in radians, then the BlastRange.
void GetGrenadeYAngle(ts_Actor* ts, int thread) {
    BlastEvent* blast = (BlastEvent*)ts_PopInt(ts, thread);
    Vec3f pos;
    Vec3f& from = pos;
    pos = ts->mtx.Pos();
    float distance = (blast->pos - pos).Length();
    int range = BLAST_OUT_OF_RANGE;
    if (distance < blast->innerRadius) range = BLAST_IN_INNER_RADIUS;
    else if (distance < blast->radius) range = BLAST_IN_RADIUS;
    ts_PushFloat(ts, thread, ArcTan(blast->pos.x - pos.x, blast->pos.z - from.z));
    ts_PushInt(ts, thread, range);
}

// Velocity that a blast gives the actor. Arguments: radius, power, x, y, z of the blast. Pushes x, y, z.
// Near the centre the actor goes up, at the radius outwards; the power falls with the square root of the distance.
void GetGrenadeBlastLaunchVector(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    float radius = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    Vec3f point;
    Vec3f& center = point;
    center.x = ts_PopFloat(ts, thread);
    center.y = ts_PopFloat(ts, thread);
    center.z = ts_PopFloat(ts, thread);
    Vec3f d = self->pos - center;
    SetY(d, 0.0f);
    float distance = d.Length();
    if (distance > 1.0f) power = power / sqrtf(distance);
    float angle = distance / radius * lbl_80406F70;
    float s = sinf(angle);
    power += 1.0f;
    float c = cosf(angle);
    Vec3f vel(d.x / distance * power * s, power * c + 1.0f, d.z / distance * power * s);
    ts_PushFloat(ts, thread, vel.x);
    ts_PushFloat(ts, thread, vel.y);
    ts_PushFloat(ts, thread, vel.z);
}

// Sends an area attack to all actors. Arguments: x, y, z, range, arc in degrees, the value
// of unk_C, kind, heading of the arc in radians.
void AttackEnemyRadius(ts_Actor* ts, int thread) {
    AreaAttackEvent attack;
    Vec3f& pos = attack.pos;
    attack.pos.x = ts_PopFloat(ts, thread);
    pos.y = ts_PopFloat(ts, thread);
    pos.z = ts_PopFloat(ts, thread);
    attack.range = ts_PopFloat(ts, thread);
    attack.unk_14 = ts_PopFloat(ts, thread);
    attack.unk_C = ts_PopFloat(ts, thread);
    attack.kind = ts_PopInt(ts, thread);
    attack.unk_18 = ts_PopFloat(ts, thread);
    attack.found = 0;
    attack.unk_28 = attack.unk_24 = 0.0f;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_AREA_ATTACK, (int)&attack, ts, 0);
}

// Members of FindTargetEvent, as FindTargetEvent__TestActor reads them: unk_14 is the width of the arc in degrees, unk_18 its heading in
// radians, unk_24 the angle of the best target so far, unk_28 the largest angle above or below in degrees, 0 for any.
//
// Looks for the target nearest to the middle of an arc. Arguments: x, y, z, range, arc, kind, heading of the arc.
// Pushes 0, 0 if there is none, else 1 and the heading to it in radians.
void KungLaoEnemyTargetCheck(ts_Actor* ts, int thread) {
    FindTargetEvent search;
    Vec3f& pos = search.pos;
    search.pos.x = ts_PopFloat(ts, thread);
    pos.y = ts_PopFloat(ts, thread);
    pos.z = ts_PopFloat(ts, thread);
    search.range = ts_PopFloat(ts, thread);
    search.unk_14 = ts_PopFloat(ts, thread);
    search.kind = ts_PopInt(ts, thread);
    search.unk_18 = ts_PopFloat(ts, thread);
    float zero = 0.0f;
    search.found = 0;
    search.unk_C = zero;
    search.unk_24 = zero;
    search.unk_28 = zero;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_FIND_TARGET, (int)&search, ts, 0);
    if (!search.found) {
        ts_PushInt(ts, thread, 0);
        ts_PushFloat(ts, thread, zero);
        return;
    }
    Vec3f d;
    d = search.found->pos - pos;
    d.Normalize();
    float heading = ArcTan(d.x, d.z);
    Camera__TryComputeHeadingBetweenXZPoints(&search.pos, search.found->pos.x, search.found->pos.z, &heading);
    // Camera__TryComputeHeadingBetweenXZPoints gave degrees.
    heading = Rad(heading);
    ts_PushInt(ts, thread, 1);
    ts_PushFloat(ts, thread, heading);
}

// The argument is an AreaAttackEvent. Pushes 0 if it does not reach the actor, else 1, or 0x2D for an attack of that kind.
void HitCheckAttackEnemyRadius(ts_Actor* ts, int thread) {
    AreaAttackEvent* attack = (AreaAttackEvent*)ts_PopInt(ts, thread);
    Vec3f d;
    d = ts->actorInfo.actor->pos - attack->pos;
    if (LenSq(d) > attack->range * attack->range) {
        ts_PushInt(ts, thread, 0);
    } else if (attack->kind == kSpecialAttack2D) {
        ts_PushInt(ts, thread, kSpecialAttack2D);
    } else {
        ts_PushInt(ts, thread, 1);
    }
}
}

// Asks an actor whether it can be a target; it may clear the answer.
static inline bool IsTarget(ts_Actor* ts, CActor* actor) {
    int ok = 1;
    {
        S32 answer = ok;
        CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_CHECK_TARGET, (int)&answer, ts, actor);
        ok = answer;
    }
    return ok == 1;
}

extern "C" {
// Looks for something to throw at: the other player, enemies, breakable objects and some other actors.
// Arguments: x, y, z, range, arc in degrees, heading of the arc. Pushes 0, 0, 0, 0 if there is none, else 1 and its position.
void ThwarkThrowTargetCheck(ts_Actor* ts, int thread) {
    FindTargetEvent search;
    Vec3f& from = search.pos;
    from.x = ts_PopFloat(ts, thread);
    from.y = ts_PopFloat(ts, thread);
    from.z = ts_PopFloat(ts, thread);
    search.range = ts_PopFloat(ts, thread);
    search.unk_14 = ts_PopFloat(ts, thread);
    search.unk_18 = ts_PopFloat(ts, thread);
    search.kind = 0;
    search.unk_C = 0.0f;
    search.found = 0;
    search.unk_24 = 0.0f;
    search.unk_28 = 20.0f;
    for (ActorListNode* node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
        CActor* actor = node->actor;
        if (IsType(actor, kClass_Avatar)) {
            if ((int)gWorld->setup->numPlayers > 1) {
                CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_FIND_TARGET, (int)&search, ts, gWorld->GetPlayer(0));
                CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_FIND_TARGET, (int)&search, ts, gWorld->GetPlayer(1));
            }
        } else if (IsType(actor, kClass_Enemy)) {
            CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_FIND_TARGET, (int)&search, ts, actor);
        } else if (IsType(actor, kClass_Exploder)) {
            CExploder* exploder = (CExploder*)actor;
            if (exploder->projectileBreaks || exploder->takGrenadeBreaks) {
                if (FindTargetEvent__TestActor(&search, actor)) search.found = actor;
            }
        } else if (IsType(actor, kClass_Simple)) {
            switch (((CSimple*)actor)->actorType) {
            case ACTOR_BEAR:
            case ACTOR_BEAVER:
            case ACTOR_BOAR:
            case ACTOR_FROG:
            case ACTOR_GATOR:
            case ACTOR_SKUNK:
            case ACTOR_SQUIRREL:
            case ACTOR_PITMONSTER:
            case ACTOR_TRAP:
            case ACTOR_TENTICLE:
            case ACTOR_TENTICLE_CANNON:
            case ACTOR_BLOBBIE:
            case ACTOR_ALCHEMY_BUG_NEST:
            case ACTOR_ALCHEMY_DREAM_SPAWNER:
            case ACTOR_TLALOC:
            case ACTOR_POWERSWITCH:
                if (FindTargetEvent__TestActor(&search, actor)) {
                    if (IsTarget(ts, actor)) search.found = actor;
                }
                break;
            }
        }
    }
    if (!search.found) {
        ts_PushInt(ts, thread, 0);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
    } else {
        // The heading is computed as in KungLaoEnemyTargetCheck, but not pushed.
        Vec3f d;
        Vec3f& pos = search.pos;
        d = search.found->pos - pos;
        d.Normalize();
        float heading = ArcTan(d.x, d.z);
        Camera__TryComputeHeadingBetweenXZPoints(&search.pos, search.found->pos.x, search.found->pos.z, &heading);
        heading = Rad(heading);
        ts_PushInt(ts, thread, 1);
        ts_PushFloat(ts, thread, search.found->pos.x);
        ts_PushFloat(ts, thread, search.found->pos.y);
        ts_PushFloat(ts, thread, search.found->pos.z);
    }
}

// Lets lightning strike the targets nearest to a point. Arguments: avatar, number of strikes, x, y, z, range, arc in degrees.
// The missiles start 5 units above their targets. Without a target two strike on the left and on the right of the avatar.
void LightningStrike(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    int count = ts_PopInt(ts, thread);
    FindTargetEvent search;
    Vec3f& center = search.pos;
    search.pos.x = ts_PopFloat(ts, thread);
    center.y = ts_PopFloat(ts, thread);
    center.z = ts_PopFloat(ts, thread);
    search.range = ts_PopFloat(ts, thread);
    search.unk_14 = ts_PopFloat(ts, thread);
    search.unk_18 = 0.0f;
    search.kind = 0;
    search.unk_C = 0.0f;
    search.found = 0;
    search.unk_24 = 0.0f;
    search.unk_28 = 0.0f;
    Mtx33 rot;
    rot.SetIdentity();
    Vec3f vel, angVel;
    angVel.x = 0.0f; angVel.y = 0.0f; angVel.z = 0.0f;
    vel.Set(0.0f, -13.0f, 0.0f);
    Vec3f pos;
    LightningTarget targets[kMaxLightningTargets];      // nearest first
    int found = 0;
    int i;
    for (i = 0; i < kMaxLightningTargets; i++) {
        targets[i].actor = 0;
        targets[i].distSq = 10000.0f;
    }
    for (ActorListNode* node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
        CActor* actor = node->actor;
        if (actor->ts->flags & kInstanceHidden) continue;
        int inArc = 0;
        if (IsType(actor, kClass_Fighter)) {
            if (FindTargetEvent__TestActor(&search, actor)) inArc = 1;
        } else if (IsType(actor, kClass_Enemy)) {
            if (FindTargetEvent__TestActor(&search, actor)) inArc = 1;
        } else if (IsType(actor, kClass_Exploder)) {
            if (FindTargetEvent__TestActor(&search, actor)) inArc = 1;
        }
        search.found = 0;
        if (inArc) {
            Vec3f d;
            d = actor->pos - search.pos;
            float distSq = LenSq(d);
            int newFound = found + 1;
            for (i = 0; i < kMaxLightningTargets; i++) {
                if (distSq < targets[i].distSq) {
                    for (int j = kMaxLightningTargets - 2; j >= i; j--) {
                        targets[j + 1].actor = targets[j].actor;
                        targets[j + 1].distSq = targets[j].distSq;
                    }
                    targets[i].actor = actor;
                    targets[i].distSq = distSq;
                    break;
                }
            }
            found = newFound;
        }
    }
    Weapon* weapon;
    WeaponDef* def;
    if (found) {
        for (i = 0; i < count; i++) {
            if (!targets[i].actor) continue;
            WeaponInventory__Add((char*)&avatar->weapons.inventory, kWeaponLightning);
            weapon = SelectWeapon(&avatar->weapons.inventory, kWeaponLightning);
            def = weapon->def;
            pos = targets[i].actor->pos;
            pos.y += 5.0f;
            CMissile* missile = FireMissile(def, &rot, &pos, &vel, &angVel, avatar, weapon, 0, 0);
            if (missile) {
                missile->mass = 0.1f;
                missile->invMass = 10.0f;
                missile->target = targets[i].actor;
            }
        }
    } else {
        WeaponInventory* weapons = &avatar->weapons.inventory;
        Vec3f* from = &avatar->pos;
        WeaponInventory__Add((char*)weapons, kWeaponLightning);
        weapon = SelectWeapon(weapons, kWeaponLightning);
        def = weapon->def;
        pos = *from;
        pos.y += 5.0f;
        MathUtil__OffsetPointXZByAngle((avatar->yaw + 1.57f) * lbl_80406F8C, 1.5f, from, &pos);
        CMissile* missile = FireMissile(def, &rot, &pos, &vel, &angVel, avatar, weapon, 0, 0);
        if (missile) missile->target = 0;
        WeaponInventory__Add((char*)weapons, kWeaponLightning);
        weapon = SelectWeapon(weapons, kWeaponLightning);
        def = weapon->def;
        pos = *from;
        pos.y += 5.0f;
        MathUtil__OffsetPointXZByAngle((avatar->yaw - 1.57f) * lbl_80406F8C, 1.5f, from, &pos);
        missile = FireMissile(def, &rot, &pos, &vel, &angVel, avatar, weapon, 0, 0);
        if (missile) missile->target = 0;
    }
}
}
