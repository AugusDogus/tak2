// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D55F4[];              // level settings
extern char lbl_803D53E4[];              // world (named points)
extern const char lbl_8034BB90[];        // ""
void fn_801E1DF8(char*, int, int);
int fn_801E1E04(char*, const char*, const char*);      // setting int
float fn_801E1E30(char*, const char*, const char*);    // setting float
char* fn_801E1E58(char*, const char*, const char*);    // setting string
int fn_80190D44(const char*, const char*);   // strcmp
char* fn_80190DEC(char*, const char*);       // strcpy
char* fn_801CC020(char*, const char*, int);  // named point
char* fn_8026C034(void);
int fn_8026C3A4(char*, char*, int);
}
struct Mover { char p0[0xa0]; VS8(a) VS3(b) virtual void SetPath(int); };
struct Enemy {
    char p0[0x1b0];
    S32 f1b0, f1b4;
    char p1b8[0x264 - 0x1b8];
    S32 configured;
    char p268[0x3f0 - 0x268];
    S32 f3f0;
    char p3f4[0x40c - 0x3f4];
    char mover[0x7ec - 0x40c];
    char happySpawner[0x38];
    S32 type, idle, alertType;
    F32 health;
    F32 alertDist, alertDistSq, nearDist, nearDistSq, farDist, farDistSq, attackRange, attackRangeSq;
    F32 scaleHappy;
    S32 groupId, startInactive, ranged, f864, patrol, stationary, teleportPoints, shield, phasing, randomScale, wander;
    F32 maxDistance, speed;
    S32 phasingBehavior;
    F32 respawnTime;
    S32 gunkHits, f898;
    S32 f89c[3];
    char patrolPath[0x34];
    S32 f8dc, f8e0;
    char p8e4[0x91c - 0x8e4];
    F32 f91c;
    char p920[0x990 - 0x920];
    S32 f990[5];
    char p9a4[0xaac - 0x9a4];
    GP(char) points[5];
};
extern "C" {
void fn_800D0554(Enemy*);
void fn_800B557C(Enemy*);
void fn_80205B5C(Enemy*, float, float, float);
}
#define READ_INT(name, member) { int v = fn_801E1E04(lbl_803D55F4, name, name); if (v != 0x7fffffff) member = v; }
#define READ_BOOL(name, member) { int v = fn_801E1E04(lbl_803D55F4, name, name); if (v != 0x7fffffff) member = v ? 1 : 0; }
#define READ_FLOAT(name, member) { float v = fn_801E1E30(lbl_803D55F4, name, name); if (v != 3.39e38f) member = v; }
#define READ_STRING(name, member) { char* v = fn_801E1E58(lbl_803D55F4, name, name); if (v) fn_80190DEC(member, v); }
#define READ_POINT(name, member) { char* v = fn_801E1E58(lbl_803D55F4, name, "named_point_1"); if (fn_80190D44(v, "")) member = fn_801CC020(lbl_803D53E4, v, 0); }

// Per-level setup of an enemy: reloads its tuning values from the level settings (a missing setting keeps the old
// value), derives the squared radii, clears the work arrays and, for type 11, reads the extra strings. An enemy
// without settings only restarts its controller.
extern "C" void fn_800B4DAC(Enemy* o)
{
    fn_800D0554(o);
    if (o->configured) {
        fn_801E1DF8(lbl_803D55F4, o->f1b4, o->f1b0);
        READ_INT("iEnemy_type", o->type)
        READ_INT("iIdleBehavior", o->idle)
        READ_INT("iAlertType", o->alertType)
        READ_FLOAT("fAlertDist", o->alertDist)
        READ_FLOAT("fNearDist", o->nearDist)
        READ_FLOAT("fFarDist", o->farDist)
        READ_FLOAT("fAttackRange", o->attackRange)
        READ_FLOAT("fHealth", o->health)
        READ_INT("iGroupID", o->groupId)
        READ_BOOL("bRanged", o->ranged)
        READ_BOOL("bPatrol", o->patrol)
        READ_BOOL("bStationary", o->stationary)
        READ_BOOL("bStartInactive", o->startInactive)
        READ_BOOL("bShield", o->shield)
        READ_BOOL("bTeleportPoints", o->teleportPoints)
        READ_BOOL("bPhasing", o->phasing)
        READ_BOOL("bRandomScale", o->randomScale)
        READ_BOOL("bWander", o->wander)
        READ_FLOAT("fMaxDistance", o->maxDistance)
        READ_FLOAT("fSpeed", o->speed)
        READ_FLOAT("fScaleHappy", o->scaleHappy)
        o->alertDistSq = o->alertDist * o->alertDist;
        o->nearDistSq = o->nearDist * o->nearDist;
        o->farDistSq = o->farDist * o->farDist;
        o->attackRangeSq = o->attackRange * o->attackRange;
        o->f8dc = 0;
        o->f8e0 = 0;
        o->gunkHits = 0;
        for (int i = 0; i < 3; i++) o->f89c[i] = 0;
        o->respawnTime = 0.0f;
        o->f898 = 0;
        o->f864 = 0;
        if (o->phasing)
            o->phasingBehavior = fn_801E1E04(lbl_803D55F4, "iPhasingBehavior", "iPhasingBehavior");
        else
            o->phasingBehavior = -1;
        if (o->teleportPoints && o->type != 1) {
            for (int i = 0; i < 5; i++) o->points[i] = 0;
            READ_POINT("named_point_1", o->points[0])
            READ_POINT("named_point_2", o->points[1])
            READ_POINT("named_point_3", o->points[2])
            READ_POINT("named_point_4", o->points[3])
            READ_POINT("named_point_5", o->points[4])
        }
        if (o->type == 11) {
            READ_INT("iGunkHits", o->gunkHits)
            READ_FLOAT("fRespawnTime", o->respawnTime)
            READ_BOOL("bHappyAttacks", o->teleportPoints)
            READ_STRING("sHappySpawner", o->happySpawner)
        }
        if (o->patrol) {
            READ_STRING("sPatrolPath", o->patrolPath)
            int path = fn_8026C3A4(fn_8026C034(), o->patrolPath, -1);
            ((Mover*)o->mover)->SetPath(path);
        }
        for (int i = 0; i < 5; i++) o->f990[i] = 0;
    } else {
        fn_800B557C(o);
        fn_80205B5C(o, o->f91c, 0.0f, 0.0f);
        o->f864 = 1;
        o->f3f0 = 5;
    }
    if (o->type == 0) {
        o->attackRange = 1.0f;
        o->attackRangeSq = 1.0f;
    }
}
