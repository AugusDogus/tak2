// Script natives of the nightmare levels: Sr. Lac with his tentacles, the blobbies and the nightmare objects.
#define OWNS_80023728
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/weapons.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80405F88;            // state of the random numbers

void ShakeCamera(float amplitude, float speed, float time, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");
int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* up, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");
// The matrix with z along dir and y as near to up as possible (for 2, 1, 1).
Mtx33 FacingMatrix(const Vec3f* dir, int row, int secondRow, int upAxis) asm("Matrix3__FromDirection");
void SendBlast(CEventDispatcher* events, int id, BlastEvent* blast, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");

void Nightmare__IsActorSrLac(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    if (IsType(actor, kClass_Floater) && actor->actorType == ACTOR_SR_LAC) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Nightmare__IsActorCatapult(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (IsType(actor, kClass_Catapult)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}
}

// Two tests of the type side by side would be merged into one range test.
static inline int HasType(const CSimple* actor, int type) { return actor->actorType == type; }

extern "C" {
// Adds the tentacles and tentacle cannons whose strParent names this actor to an array and pushes their number.
void Nightmare__FillSrLacList(ts_Actor* ts, int thread) {
    Array<CActor*>* list = (Array<CActor*>*)ts_PopInt(ts, thread);
    int count = 0;
    int owned1;
    CActor* found1;
    int owned2;
    CActor* found2;
    ActorListNode* n;
    for (n = gActorMgr->protagonists.Next(0); n; n = gActorMgr->protagonists.Next(n)) {
        CSimple* actor = (CSimple*)(CActor*)n->actor;
        if (IsType(actor, kClass_Simple) && (HasType(actor, ACTOR_TENTICLE) || HasType(actor, ACTOR_TENTICLE_CANNON))) {
            CActor* self = ts->actorInfo.actor;
            const char* parent = ScriptGetVariableString(actor->ts, TS_THREAD_AI, "strParent", &owned1);
            if (strcasecmp(self->ts->Name(), parent) == 0) {
                found1 = actor;
                list->Add(found1);
                count++;
            }
        }
    }
    for (n = gActorMgr->nonProtagonists.Next(0); n; n = gActorMgr->nonProtagonists.Next(n)) {
        CSimple* actor = (CSimple*)(CActor*)n->actor;
        if (IsType(actor, kClass_Simple) && (HasType(actor, ACTOR_TENTICLE) || HasType(actor, ACTOR_TENTICLE_CANNON))) {
            CActor* self = ts->actorInfo.actor;
            const char* parent = ScriptGetVariableString(actor->ts, TS_THREAD_AI, "strParent", &owned2);
            if (strcasecmp(self->ts->Name(), parent) == 0) {
                found2 = actor;
                list->Add(found2);
                count++;
            }
        }
    }
    ts_PushInt(ts, thread, count);
}

// Adds the actors of type nightmare_object to an array and pushes their number.
void Nightmare__FillListWithNightmareObjects(ts_Actor* ts, int thread) {
    Array<CActor*>* list = (Array<CActor*>*)ts_PopInt(ts, thread);
    int count = 0;
    CActor* found1;
    CActor* found2;
    ActorListNode* n;
    for (n = gActorMgr->protagonists.Next(0); n; n = gActorMgr->protagonists.Next(n)) {
        CSimple* actor = (CSimple*)(CActor*)n->actor;
        if (IsType(actor, kClass_Simple) && actor->actorType == ACTOR_NIGHTMARE_OBJECT) {
            found1 = actor;
            list->Add(found1);
            count++;
        }
    }
    for (n = gActorMgr->nonProtagonists.Next(0); n; n = gActorMgr->nonProtagonists.Next(n)) {
        CSimple* actor = (CSimple*)(CActor*)n->actor;
        if (IsType(actor, kClass_Simple) && actor->actorType == ACTOR_NIGHTMARE_OBJECT) {
            found2 = actor;
            list->Add(found2);
            count++;
        }
    }
    ts_PushInt(ts, thread, count);
}

// The tip of the tentacle hits the ground: the camera shakes and a blast goes to the avatar if it is less than 3.5 m
// away and not more than 0.5 m above the tip. Arguments: avatar, tentacle.
void Nightmare__SrlacTenticleGroundPound(ts_Actor* ts, int thread) {
    CActor* avatar = (CActor*)ts_PopInt(ts, thread);
    CActor* tentacle = (CActor*)ts_PopInt(ts, thread);
    Vec3f pos;
    Vec3f d;
    pos = CActor__GetBonePos(tentacle, ((Bone*)CActor__GetBoneByName(tentacle, "tenticle8a"))->b.id);
    Vec3f* avatarPos = &avatar->pos;
    d = *avatarPos - pos;
    float above = 0.5f;
    Vec3f* p = &pos;
    p->y = tentacle->pos.y + above;
    ShakeCamera(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, gCameraMgr, pos);
    SpawnEffect("AxeSwing", p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (LenXZ(d) < 3.5f && avatarPos->y - p->y < above) {
        BlastEvent blast;
        blast.pos = pos;
        blast.radius = 3.5f;
        blast.innerRadius = 2.5f;
        blast.power = 0.25f;
        blast.knockUp = 1;
        SendBlast(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST, &blast, tentacle, avatar);
    }
}

// Throws the avatar to the side, seen from the tentacle: 2.5 m in animation 0x400 of the tentacle, otherwise 5 m.
// Arguments: avatar, tentacle.
void Nightmare__SrlacTenticleHitTak(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    CActor* tentacle = (CActor*)ts_PopInt(ts, thread);
    Vec3f offset(0.0f, 0.0f, 0.0f);
    if (tentacle->ts->threads[TS_THREAD_ANIM]->label == 0x400) offset.x = -2.5f;
    else offset.x = -5.0f;
    Vec3f* pos = &avatar->pos;
    Vec3f d;
    Vec3f goal;
    Mtx33 facing;                       // z away from the tentacle
    Matrix3__FromDirection(&facing, &(d = *pos - tentacle->pos), 2, 1, 1);
    goal = offset * facing;
    goal = goal + *pos;
    float y = pos->y;
    goal.y = y;
    CAvatar__JumpToAboveGoal(avatar, &goal, y + 2.0f);
    CAvatar__JumpToAboveBoth(avatar, &goal, 0.75f);
    if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
}

// Throws the avatar 7 m away from the head. Arguments: avatar, head.
void Nightmare__SrlacHeadHitTak(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    Vec3f offset;
    Vec3f* o = &offset;
    CActor* head = (CActor*)ts_PopInt(ts, thread);
    Vec3f* pos = &avatar->pos;
    o->Set(0.0f, 0.0f, 7.0f);
    Vec3f d;
    Vec3f goal;
    Mtx33 facing;                       // z away from the head
    Matrix3__FromDirection(&facing, &(d = *pos - head->pos), 2, 1, 1);
    goal = *o * facing;
    goal = goal + *pos;
    float y = pos->y;
    goal.y = y;
    CAvatar__JumpToAboveGoal(avatar, &goal, y + 1.0f);
    CAvatar__JumpToAboveBoth(avatar, &goal, 0.75f);
    if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
}

// Pushes the point where the avatar will be in half a second if it runs straight on.
void Nightmare__SrlacGetAvatarTarget(ts_Actor* ts, int thread) {
    CActor* avatar = (CActor*)ts_PopInt(ts, thread);
    Vec3f target(0.0f, 0.0f, 0.5f);
    Vec3f* t = &target;
    target = *t * avatar->vel.Length();
    target = *t * avatar->rot;
    target = *t + avatar->pos;
    ts_PushFloat(ts, thread, target.x);
    ts_PushFloat(ts, thread, t->y);
    ts_PushFloat(ts, thread, t->z);
}

// Pushes whether a weapon hit is of the kind that a blobbie asks for. Arguments: kind, avatar, weapon. Most kinds are
// moves of the avatar, told by its animation; 9 is the bolas.
void Nightmare__IsBlobbieHit(ts_Actor* ts, int thread) {
    int hit = 0;
    int kind = ts_PopInt(ts, thread);
    CAvatar* avatar = (CAvatar*)ts_PopInt(ts, thread);
    Weapon* weapon = (Weapon*)ts_PopInt(ts, thread);
    short action = avatar->ts->threads[TS_THREAD_ANIM]->label;
    switch (kind) {
    case 0: if (weapon->def->GetKind() == kWeaponMelee) hit = 1; break;
    case 1: if (weapon->def->GetKind() == kWeaponProjectile) hit = 1; break;
    case 2: if (avatar->hitFlags & 8) hit = 1; break;
    case 3: if (action == 0x5600 || action == 0x5601) hit = 1; break;
    case 4: if (action == 0x4400 || action == 0x4401) hit = 1; break;
    case 5: if (action == 0x3F00) hit = 1; break;
    case 6: if (action == 0x3E04) hit = 1; break;
    case 7: break;
    case 8: if (action == 0x3E05 || action == 0x3E06) hit = 1; break;
    case 9: if (weapon->def->type == 0x24) hit = 1; break;
    }
    int result = 0;
    if (hit) result = 1;
    ts_PushInt(ts, thread, result);
}

}

// Flags::operator| with a result that starts at 0, which the code needs here.
static inline Flags With(const Flags& flags, U32 more) {
    Flags r(0);
    r.v = flags.v | more;
    return r;
}
static inline void SetVel(CActor* actor, const Vec3f& vel) { actor->vel = vel; }

extern "C" {
// Throws three small dream manas from a point. The direction depends on the animation of the avatar, seen from it.
// Arguments: avatar, the actor that was hit, the point.
void Nightmare__SpawnMiniPickups(ts_Actor* ts, int thread) {
    CActor* avatar = (CActor*)ts_PopInt(ts, thread);
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    Vec3f d;
    Vec3f pos;
    pos.x = ts_PopFloat(ts, thread);
    pos.y = ts_PopFloat(ts, thread);
    pos.z = ts_PopFloat(ts, thread);
    Mtx33 facing = FacingMatrix(&(d = actor->CActor::pos - avatar->pos), 2, 1, 1);     // z away from the avatar
    for (int i = 0; i < 3; i++) {
        Vec3f vel;
        vel.x = 0.0f; vel.y = 0.0f; vel.z = 0.0f;
        switch (avatar->ts->threads[TS_THREAD_ANIM]->label) {
        case 0x3E01:
            vel.x = RandRange(&lbl_80405F88, 2.5f, 1.5f);
            vel.z = RandRange(&lbl_80405F88, 1.5f, 0.5f);
            SetY(vel, 4.0f);
            break;
        case 0x3E02:
            vel.x = RandRange(&lbl_80405F88, -2.5f, -1.5f);
            vel.z = RandRange(&lbl_80405F88, 1.5f, 0.5f);
            SetY(vel, 4.0f);
            break;
        case 0x3E04:
            vel.x = RandRange(&lbl_80405F88, -0.75f, 0.75f);
            vel.z = RandRange(&lbl_80405F88, 3.5f, 2.0f);
            SetY(vel, 7.0f);
            break;
        default:
            vel.x = RandRange(&lbl_80405F88, -0.75f, 0.75f);
            vel.z = RandRange(&lbl_80405F88, -2.5f, -1.5f);
            SetY(vel, 3.0f);
            break;
        }
        vel = vel * facing;
        CPickup* pickup = new CPickup(PICKUP_MINI_DREAM_MANA, pos, actor->visibilitySet);
        SetVel(pickup, vel);
        pickup->excludeMask = With(With(pickup->excludeMask, kLayer00000001.v), kLayer00000020.v);
        pickup->respawn = 1.0f;
        CPickup__SetDeathTimer(pickup, RandRange(&lbl_80405F88, 3.0f, 4.0f));
    }
}
}
