// Script natives of single enemies and of the groups that enemies with the same iGroupID form.
#define OWNS_80023728
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/world.h"

enum { kEnemyStateDead = 5 };       // CEnemy::state

// Place of an enemy in its group.
struct EnemyGroupMember {
    GP(CEnemy) enemy;
    S32 state;                      // 0x04, copies of the members of the enemy
    S32 statePhase;                 // 0x08
    S32 slot;                       // 0x0C, -1 for none
    F32 since;                      // 0x10, game time
    F32 until;                      // 0x14, -1 for none
};
SIZE_CHECK(EnemyGroupMember, 0x18);

// Start of the group, which has 0x5500 bytes.
struct EnemyGroup {
    S32 id;
    Array<EnemyGroupMember> members; // 0x04
};

static inline EnemyGroup* FindGroup(int id) { return (EnemyGroup*)EnemyGroup__Find(id); }

extern "C" {
extern S32 gShadows;
// Static local of EnemyGroup__SurroundTak, the middle of the arena, and whether it is set.
extern Vec3f lbl_803BEDD4;
extern S32 lbl_80405B64;
}

static inline void* ShadowMgr() { return (void*)gShadows; }
static inline void* ShadowTexture(CWorld* world) { return (void*)world->shadowTexture; }
static inline WeaponRegistry* Weapons(CWorld* world) { return &world->weapons; }
static inline void SetDeleteWhenUnlisted(CActor* actor, int on) { actor->deleteWhenUnlisted = on; }

extern "C" {
// Arguments: enemy, name of the state, a number or a text for it.
void Enemy__SetState(ts_Actor* ts, int thread) {
    char* text = 0;
    CActor* enemy = ts_PopActor(ts, thread, 0);
    int number = 0;
    int nameOwned;
    char* name = ts_PopString(ts, thread, &nameOwned);
    int textOwned = 0;
    ts_Thread* t = ts->threads[thread];
    float value = 0.0f;
    switch (t->stackTypes[t->sp]) {
    case TS_INT: number = ts_PopInt(ts, thread); break;
    case TS_FLOAT: value = ts_PopFloat(ts, thread); break;
    case TS_STRING: text = ts_PopString(ts, thread, &textOwned); break;
    default: return;
    }
    Enemy_SetStateByName((char*)enemy, name, number, text, value);
    if (nameOwned && name) delete[] name;
    if (textOwned && text) delete[] text;
}

void Enemy__AddToGroup(ts_Actor* ts, int thread) {
    CActor* enemy = ts_PopActor(ts, thread, 0);
    CEnemy__SetGroup((char*)enemy, ts_PopInt(ts, thread));
}

// Pushes whether the actor is an enemy and the number of its group; 0 and -1 without an actor.
void Enemy__IsActorEnemy(ts_Actor* ts, int thread) {
    CEnemy* enemy = (CEnemy*)ts_PopActor(ts, thread, 1);
    if (enemy) {
        ts_PushInt(ts, thread, IsType(enemy, kClass_Enemy));
        ts_PushInt(ts, thread, enemy->groupId);
    } else {
        ts_PushInt(ts, thread, 0);
        ts_PushInt(ts, thread, -1);
    }
}

// Without an actor it pushes the integer -1.
void Enemy__GetHealth(ts_Actor* ts, int thread) {
    CEnemy* enemy = (CEnemy*)ts_PopActor(ts, thread, 1);
    if (enemy) ts_PushFloat(ts, thread, enemy->health);
    else ts_PushInt(ts, thread, -1);
}

// Arguments: the new enemy, its spawner. The enemy flies up and forwards out of the spawner, in state 0x1B.
void Enemy__SetSpawnedHeadingAndVelocity(ts_Actor* ts, int thread) {
    CEnemy* enemy = (CEnemy*)ts_PopInt(ts, thread);
    CSimple* spawner = (CSimple*)ts_PopActor(ts, thread, 1);
    CSimple__RotateToYAngle(enemy, spawner->angles.y, 0.0f, 0.0f);
    Vec3f vel;
    Vec3f* v = &vel;
    v->x = 0.0f;
    v->y = v->z = 3.0f;
    vel = vel * spawner->rot;
    enemy->vel = vel;
    CEnemy__SetState(enemy, 0x1B);
}

// Removes the enemies that were not placed in the level.
void Enemy__KillAllSpawned() {
    ActorListNode* n = gActorMgr->protagonists.Next(0);
    while (n) {
        CEnemy* enemy = (CEnemy*)(CActor*)n->actor;
        if (IsType(enemy, kClass_Enemy) && enemy->unk_864 == 1) CActor__MarkForDeath(enemy, 0.0f);
        n = gActorMgr->protagonists.Next(n);
    }
}

// Arguments: group, what to do with its enemies: 0 show them and let them become active,
// 1 hide them and keep them inactive, 2 remove them.
void EnemyGroup__Activate(ts_Actor* ts, int thread) {
    int id = ts_PopInt(ts, thread);
    int mode = ts_PopInt(ts, thread);
    EnemyGroup* group = FindGroup(id);
    if (group) {
        for (int i = 0; i < group->members.Count(); i++) {
            CEnemy* enemy = group->members.At(i).enemy;
            switch (mode) {
            case 0:
                enemy->envActiveLocked = mode;
                enemy->Actor_v11(0);
                break;
            case 1:
                enemy->envActive = 0;
                enemy->envActiveLocked = mode;
                CSimple__UpdateCollisionMask(enemy);
                enemy->Actor_v11(1);
                break;
            case 2:
                CActor__MarkForDeath(enemy, 0.0f);
                break;
            }
        }
    }
}

void EnemyGroup__GetCount(ts_Actor* ts, int thread) {
    int count = 0;
    EnemyGroup* group = FindGroup(ts_PopInt(ts, thread));
    if (group) count = group->members.count;
    ts_PushInt(ts, thread, count);
}

void EnemyGroup__GetNumShaman(ts_Actor* ts, int thread) {
    int count = 0;
    EnemyGroup* group = FindGroup(ts_PopInt(ts, thread));
    if (group) count = EnemyGroup__CountKind((char*)group, ENEMY_SHAMAN);
    ts_PushInt(ts, thread, count);
}

// Arguments: group, the event groups (EventGroup) that are told when one of its enemies is removed.
void EnemyGroup__RequestDeathEvent(ts_Actor* ts, int thread) {
    int id = ts_PopInt(ts, thread);
    int events = ts_PopInt(ts, thread);
    EnemyGroup* group = FindGroup(id);
    if (group) {
        for (int i = 0; i < group->members.Count(); i++) group->members.At(i).enemy->deathEvents |= events;
    }
}

// Starts a wave. Arguments: group, whether to place three automatic catapults 10 m around the middle of the arena, turned
// towards it. The enemies of the group are placed around the avatar as they stand around the named point
// "Wave<group>_StartPositions", or in a circle of 6 m if there is no such point.
void EnemyGroup__SurroundTak(ts_Actor* ts, int thread) {
    int wave = ts_PopInt(ts, thread);
    int catapults = ts_PopInt(ts, thread) != 0;
    if (catapults) {
        if (!lbl_80405B64) {
            lbl_803BEDD4.Set(0.0f, -4.3f, 0.0f);
            lbl_80405B64 = 1;
        }
        for (int i = 0; i < 3; i++) {
            float angle = (float)i * lbl_80406F6C * 0.33333334f;
            float y = 0.0f;
            Vec3f offset(sinf(angle) * 10.0f, y, cosf(angle) * 10.0f);
            Vec3f pos = lbl_803BEDD4 + offset;
            CCatapult* catapult = new CCatapult(0, 0, 0, ShadowMgr(), ShadowTexture(gWorld), Weapons(gWorld), &pos,
                                                WrapPi(angle + lbl_80406F68), -1);
            Cast__AddProtagonist(gActorMgr, catapult);
            SetDeleteWhenUnlisted(catapult, 1);
            CCatapult__SetAutomatic((char*)catapult);
        }
    }
    EnemyGroup* group = FindGroup(wave);
    if (group) {
        CAvatar* avatar = gWorld->GetPlayer(0);
        char name[0x20];
        sprintf(name, "Wave%d_StartPositions", wave);
        Vec3f* center = NamedPoint__FindByName((char*)&gDataPath, name, 0);
        for (int i = 0; i < group->members.Count(); i++) {
            CEnemy* enemy = group->members.At(i).enemy;
            Vec3f offset;
            if (center) {
                offset = enemy->CActor::pos - *center;
                SetY(offset, 0.0f);
            } else {
                float angle = (float)i * lbl_80406F6C / (float)group->members.Count();
                offset.Set(sinf(angle) * 6.0f, 0.0f, cosf(angle) * 6.0f);
            }
            enemy->CActor::pos = avatar->pos + offset;
            enemy->home = enemy->CActor::pos;
        }
    }
}

// Pushes 1 also if there is no such group.
void EnemyGroup__IsAllDead(ts_Actor* ts, int thread) {
    int all = 1;
    EnemyGroup* group = FindGroup(ts_PopInt(ts, thread));
    if (group) {
        int count = group->members.Count();
        for (int i = 0; i < count; i++) {
            if (group->members.At(i).enemy->state != kEnemyStateDead) {
                all = 0;
                break;
            }
        }
    }
    ts_PushInt(ts, thread, all);
}

void EnemyGroup__IsAllShamanDead(ts_Actor* ts, int thread) {
    int all = 1;
    EnemyGroup* group = FindGroup(ts_PopInt(ts, thread));
    if (group) {
        int count = group->members.Count();
        for (int i = 0; i < count; i++) {
            CEnemy* enemy = group->members.At(i).enemy;
            if (enemy && enemy->kind == ENEMY_SHAMAN && enemy->state != kEnemyStateDead) {
                all = 0;
                break;
            }
        }
    }
    ts_PushInt(ts, thread, all);
}

// Arguments: group, offset.
void EnemyGroup__TeleportOffset(ts_Actor* ts, int thread) {
    int id = ts_PopInt(ts, thread);
    Vec3f offset(ts_PopFloat(ts, thread), ts_PopFloat(ts, thread), ts_PopFloat(ts, thread));
    EnemyGroup* group = FindGroup(id);
    if (group) {
        int count = group->members.Count();
        for (int i = 0; i < count; i++) {
            CEnemy* enemy = group->members.At(i).enemy;
            if (enemy) enemy->CActor::pos += offset;
        }
    }
}
}
