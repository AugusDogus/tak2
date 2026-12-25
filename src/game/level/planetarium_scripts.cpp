// Script natives of the Planetarium: the power cannon, the nutcracker throne, the towers, switches and electric charges.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/model.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"

static inline float GetScriptFloat(CActor* actor, const char* name) {
    return ScriptGetVariableFloat((ts_Actor*)actor->ts, TS_THREAD_AI, name);
}

extern "C" {

// Hides the movers of one kind that are farther from an actor than a distance, and shows the hidden ones that are nearer.
// Arguments: actor, kind (0 charge, 1 tower, 2 gunk, 3 delayed rift floater), square of the distance.
void Planetarium__MonitorLOD(ts_Actor* ts, int thread) {
    CActor* from = ts_PopActor(ts, thread, 0);
    int type = ts_PopInt(ts, thread);
    float rangeSq = ts_PopFloat(ts, thread);
    switch (type) {
    case 0: type = ACTOR_CIRCUITCHARGE; break;
    case 1: type = ACTOR_POWERTOWER; break;
    case 2: type = ACTOR_CIRCUITGUNK; break;
    case 3: type = ACTOR_RIFT_KILL_FLOATER_DELAY; break;
    default: return;
    }
    Vec3f center = from->pos;
    // Hiding and showing takes the node out of its list, so the walk goes on from the node before it.
    ActorListNode* prev = 0;
    ActorListNode* node;
    for (node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
        CSimple* actor = (CSimple*)(CActor*)node->actor;
        if (IsType(actor, kClass_Mover) && actor->actorType == type) {
            Vec3f d;
            d = actor->pos - center;
            float distSq = LenSq(d);
            if (distSq > rangeSq) {
                CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | 0x14F, 0, 0, actor);
                CProtagonist__DisableCollision(actor);
                node = prev;
            }
        }
        prev = node;
    }
    prev = 0;
    for (node = gActorMgr->nonProtagonists.head; node; node = gActorMgr->nonProtagonists.Next(node)) {
        CSimple* actor = (CSimple*)(CActor*)node->actor;
        if (IsType(actor, kClass_Mover) && actor->actorType == type) {
            Vec3f d;
            d = actor->pos - center;
            float distSq = LenSq(d);
            if (distSq < rangeSq) {
                CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | 0x14F, (void*)1, 0, actor);
                CProtagonist__EnableCollision(actor);
                node = prev;
            }
        }
        prev = node;
    }
}

void Planetarium__SetCannonActive(ts_Actor* ts, int thread) {
    CPowerCannon* cannon = (CPowerCannon*)ts_PopActor(ts, thread, 0);
    cannon->cannonActive = ts_PopInt(ts, thread) != 0;
}

// The angle is in degrees, 360 for no limit.
void Planetarium__SetAllowedRotationAngle(ts_Actor* ts, int thread) {
    CPowerCannon* cannon = (CPowerCannon*)ts_PopActor(ts, thread, 0);
    cannon->turnRange = ts_PopFloat(ts, thread);
}

void Planetarium__SetCannonType(ts_Actor* ts, int thread) {
    CPowerCannon* cannon = (CPowerCannon*)ts_PopActor(ts, thread, 0);
    cannon->large = ts_PopInt(ts, thread);
}

void Planetarium__IsActorCharge(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 1);
    if (!actor) ts_PushInt(ts, thread, 0);
    else if (IsType(actor, kClass_Mover) && actor->actorType == ACTOR_CIRCUITCHARGE) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Planetarium__IsActorFlea(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 1);
    if (!actor) ts_PushInt(ts, thread, 0);
    else if (IsType(actor, kClass_Mover) && actor->actorType == ACTOR_FLEA) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Pushes the speed of the nutcracker throne that the player rides, 0 without one.
void Planetarium__GetNtcrkrSpeed(ts_Actor* ts, int thread) {
    CAvatar* player = gWorld->GetPlayer(0);
    float speed = 0.0f;
    if (player->mode == AVATAR_MODE_MOUNT) {
        GP(AvatarMode)* modes = player->modes;
        // State 0 rides, 1 is attached, 2 sits on the throne.
        if (AvatarModeMount__GetStateId((AvatarModeMount*)modes[AVATAR_MODE_MOUNT]) == 2)
            speed = ((CNutcracker*)AvatarModeMount__GetMover((AvatarModeMount*)modes[player->mode]))->lastSpeed;
    }
    ts_PushFloat(ts, thread, speed);
}

// Pushes how far that throne is on its path, from 0 to 1.
void Planetarium__GetNtcrkrDistFromT(ts_Actor* ts, int thread) {
    CAvatar* player = gWorld->GetPlayer(0);
    float t = 0.0f;
    if (player->mode == AVATAR_MODE_MOUNT) {
        GP(AvatarMode)* modes = player->modes;
        if (AvatarModeMount__GetStateId((AvatarModeMount*)modes[AVATAR_MODE_MOUNT]) == 2) {
            PathFollower& follower = *(CNutcracker*)AvatarModeMount__GetMover((AvatarModeMount*)modes[player->mode]);
            t = follower.distance / CPath__GetLength(follower.path);
        }
    }
    ts_PushFloat(ts, thread, t);
}

// Arguments: cannon, pitch, heading and roll in radians.
void Planetarium__SetCannonAngle(ts_Actor* ts, int thread) {
    CPowerCannon* cannon = (CPowerCannon*)ts_PopActor(ts, thread, 0);
    Vec3f& angles = cannon->aimAngles;
    angles.x = ts_PopFloat(ts, thread);
    angles.y = ts_PopFloat(ts, thread);
    angles.z = ts_PopFloat(ts, thread);
    cannon->rot.SetRotZ(angles.z);
    Mat33 t;
    Mat33& turn = t;
    turn.SetRotX(angles.x);
    cannon->rot.Mul(turn);
    turn.SetRotY(angles.y);
    cannon->rot.Mul(turn);
}

void Planetarium__GetCannonAngle(ts_Actor* ts, int thread) {
    Vec3f* angles = &((CPowerCannon*)ts_PopActor(ts, thread, 0))->aimAngles;
    ts_PushFloat(ts, thread, angles->x);
    ts_PushFloat(ts, thread, angles->y);
    ts_PushFloat(ts, thread, angles->z);
}

// Arguments: avatar, cannon.
void Planetarium__IsRidingCannon(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    CActor* cannon = ts_PopActor(ts, thread, 1);
    int riding = 0;
    if (avatar->mode == AVATAR_MODE_MOUNT) riding = AvatarModeMount__GetMover((AvatarModeMount*)avatar->modes[AVATAR_MODE_MOUNT]) == cannon;
    ts_PushInt(ts, thread, riding);
}

// Turns a bone about the z axis of its rest pose. Arguments: actor, name of the bone, angle in radians.
void Planetarium__RotateBoneVelTower(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float angle = ts_PopFloat(ts, thread);
    Bone* bone = (Bone*)CActor__GetBoneByName(actor, name);
    Vec3f rest;
    Mtx44 r;
    Vec3f origin = bone->def->bind.Pos();
    Mtx44& m = bone->local;
    // To the space of the rest pose, the turn, and back.
    m.SetTranslate(-origin);
    Matrix__ToEulerAngles(&bone->def->bind, &rest);
    r.SetRotY(-Y(rest));
    m = m * r;
    r.SetRotX(-rest.x);
    m = m * r;
    r.SetRotZ(-Z(rest));
    m = m * r;
    r.SetRotZ(angle);
    m = m * r;
    r.SetRotZ(Z(rest));
    m = m * r;
    r.SetRotX(rest.x);
    m = m * r;
    r.SetRotY(Y(rest));
    m = m * r;
    r.SetTranslate(origin);
    m = m * r;
    Bone__MarkTransformDirty(bone);
    if (owned && name) delete[] name;
}

// Arguments: name, count. Pushes 1 if all switches name1 to name<count> are on at the same time, and then locks them on.
// The script variable curOnTime of a switch is the time it stays on, -1 for ever.
// The \0 is a guess: retail has a second string "%s%d" for this function, which must have differed from that of the trigger boxes.
void Planetarium__AreMultSwitchesActive(ts_Actor* ts, int thread) {
    int active = 1;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int count = ts_PopInt(ts, thread);
    char switchName[0x20];
    int i;
    for (i = 1; i <= count; i++) {
        sprintf(switchName, "%s%d\0", name, i);
        float time = GetScriptFloat(CActorMgr__FindSimpleByName(switchName), "curOnTime");
        if (time != -1.0f && !(time > 0.0f)) {
            active = 0;
            break;
        }
    }
    if (active) {
        for (i = 1; i <= count; i++) {
            sprintf(switchName, "%s%d\0", name, i);
            CSimple* device = CActorMgr__FindSimpleByName(switchName);
            ts_SetVarFloat(device->ts, TS_THREAD_AI, "curOnTime", -1.0f);
            ts_SetVarFloat(device->ts, TS_THREAD_AI, "onTime", -1.0f);
            ts_SetVarInt(device->ts, TS_THREAD_AI, "bIsLockedOn", 1);
        }
    }
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, active);
}
}
