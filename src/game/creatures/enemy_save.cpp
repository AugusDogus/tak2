// CEnemy in a saved game, its collision box, and the order of the enemy kinds as targets.
#define OWNS_800D34A0
#include "game/functions.h"
#include "game/engine.h"
#include "game/floater.h"

extern "C" {
void CEnemy__DropDreamMana(CEnemy* self);
int CActor__CountDreamManaNear(CActor* self, float range);
int CEnemy__GetRecordSize(CEnemy* self);
int CEnemy__SetBox(CEnemy* self, float x, float y, float z, float height);
void CEnemy__SetBoxFromVector(CEnemy* self, const Vec3f* halfSize, float height);
int EnemyKind__GetTargetRank(int kind);
}

// CEnemy::state
enum {
    kEnemyIdle = 1,
    kEnemyWithPartner = 0x10,   // a grunt and its partner, or a warrior that fetches one
    kEnemyCarried = 0x11
};

// CEnemy::phasingState
enum {
    kPhasingTransparent = 2,
    kPhasingInvisible = 4
};

// CEnemy::height without a height: the center of the box stays where it is.
#define NO_HEIGHT -100.0f

// Parts of CEnemy that are saved as a whole.
struct EnemySettings {              // 0x824
    S32 kind;
    char unk_4[8];
    F32 health;                     // 0x0C
    char unk_10[0x60];
    S32 gunkHits;                   // 0x70
    S32 phasingState;               // 0x74
    S32 helpers[3];                 // 0x78
    char patrolPath[0x34];          // 0x84
    S32 effects[2];                 // 0xB8
    S32 unk_C0;
    S32 loopSounds[2];              // 0xC4
    S32 unk_CC;
    char unk_D0[0x10];
    S32 holding;                    // 0xE0
};
SIZE_CHECK(EnemySettings, 0xE4);
struct EnemyStateBlock { S32 words[20]; };      // 0x928, state to stateFlags
struct EnemyAimBlock { S32 words[6]; };         // 0x978, aim to aimDistSq
struct EnemyMoveBlock { S32 words[6]; };        // 0xA20, moveOn to turnTime
struct EnemyHitBlock { S32 words[16]; };        // 0xA38, hit

// Saved part of an enemy, before the part of CFighter.
struct EnemyRecord {
    F32 flightStart;
    EnemySettings settings;         // 0x004
    EnemyStateBlock state;          // 0x0E8
    EnemyAimBlock aim;              // 0x138
    EnemyMoveBlock move;            // 0x150
    EnemyHitBlock hit;              // 0x168
    Vec3f home;                     // 0x1A8
    Vec3f startPos;                 // 0x1B4
    F32 height;                     // 0x1C0
    Vec3f halfSize;                 // 0x1C4
    S32 namedPoint;                 // 0x1D0
    S32 keepMoving;
    char happySpawner[0x38];        // 0x1D8
};
SIZE_CHECK(EnemyRecord, 0x210);

// Keeps two compares of the state apart, which would become one range test.
static inline int State(CEnemy* enemy) { return enemy->state; }
// These two are not the same to the compiler.
static inline void SetObbCenter(CSimple* actor, const Vec3f& center) { actor->obbCenter = center; }
static inline void MoveObbCenter(CSimple* actor) { actor->obbCenter = actor->obbCenterLocal * actor->rot + actor->pos; }

extern "C" int CEnemy__GetRecordSize(CEnemy* self) { return sizeof(EnemyRecord); }

int CEnemy::Actor_v22() { return CEnemy__GetRecordSize(this) + CFighter::Actor_v22(); }

// Effects, sounds and helpers are not saved. After loading, a warrior gets its collision volumes again, a half transparent or
// invisible enemy its look, and enemies in the middle of an attack with a partner start again.
int CEnemy::Actor_v23(void* data, int save)
{
    EnemyRecord* record = (EnemyRecord*)data;
    if (save) {
        record->flightStart = flightStart;
        record->settings = (EnemySettings&)kind;
        record->settings.holding = 0;
        record->settings.effects[0] = 0;
        record->settings.effects[1] = 0;
        record->settings.loopSounds[0] = 0;
        record->settings.loopSounds[1] = 0;
        record->settings.unk_C0 = 0;
        record->settings.unk_CC = 0;
        if (kind == ENEMY_HAPPY) record->settings.gunkHits = gunkHits;
        else record->settings.gunkHits = 0;
        for (int i = 0; i < 3; i++) record->settings.helpers[i] = 0;
        record->hit = (EnemyHitBlock&)hit;
        record->move = (EnemyMoveBlock&)moveOn;
        record->state = (EnemyStateBlock&)state;
        record->aim = (EnemyAimBlock&)aim;
        record->home = home;
        record->startPos = startPos;
        record->namedPoint = namedPoint;
        record->keepMoving = keepMoving;
        record->height = height;
        record->halfSize = halfSize;
        strcpy(record->happySpawner, happySpawner);
    } else {
        flightStart = record->flightStart;
        (EnemySettings&)kind = record->settings;
        (EnemyHitBlock&)hit = record->hit;
        (EnemyMoveBlock&)moveOn = record->move;
        (EnemyStateBlock&)state = record->state;
        (EnemyAimBlock&)aim = record->aim;
        home = record->home;
        startPos = record->startPos;
        namedPoint = record->namedPoint;
        keepMoving = record->keepMoving;
        height = record->height;
        CEnemy__SetBoxFromVector(this, &record->halfSize, height);
        strcpy(happySpawner, record->happySpawner);
        if (kind == ENEMY_WARRIOR) {
            CProtagonist__CreateVolumes(this, 9);
            CProtagonist__AddBoneVolumeByName(this, "thighright");
            CProtagonist__AddBoneVolumeByName(this, "thighleft");
            CProtagonist__AddBoneVolumeByName(this, "bicepright");
            CProtagonist__AddBoneVolumeByName(this, "handright");
            CProtagonist__AddBoneVolumeByName(this, "bicepleft");
            CProtagonist__AddBoneVolumeByName(this, "handleft");
            CProtagonist__AddBoneVolumeByName(this, "head");
            CProtagonist__AddBoneVolumeByName(this, "spine1");
            CProtagonist__AddBoneVolumeByName(this, "club3");
            CProtagonist__EndVolumes(this);
            Vec3f scale;
            scale.Set(0.5f, 0.5f, 0.5f);
            CProtagonist__ScaleBoneVolume(this, "head", &scale);
            scale.Set(0.25f, 0.25f, 0.25f);
            CProtagonist__ScaleBoneVolume(this, "club3", &scale);
            Protagonist_v37(1);
        }
        if (phasingState == kPhasingInvisible) {
            CSimple__SetAlpha(this, 0.0f);
            if (Cast__IsProtagonist(this)) CProtagonist__DisableCollision(this);
            if (kind == ENEMY_ANGLER && CActor__CountDreamManaNear(this, 6.0f) <= 9) CEnemy__DropDreamMana(this);
            if (kind == ENEMY_SPIDER_ANG && CActor__CountDreamManaNear(this, 6.0f) <= 4) CEnemy__DropDreamMana(this);
        } else if (phasingState == kPhasingTransparent) {
            CSimple__SetAlpha(this, 0.35f);
            Instance__SetHolographic(ts, 1);
            if (!Cast__IsProtagonist(this)) CProtagonist__EnableCollision(this);
        }
    }
    CFighter::Actor_v23((char*)record + CEnemy__GetRecordSize(this), save);
    if (!save) {
        if (kind == ENEMY_GRUNT && (State(this) == kEnemyWithPartner || State(this) == kEnemyCarried)) {
            CEnemy__SetBox(this, 0.5f, 0.8f, 0.5f, NO_HEIGHT);
            gravity = -9.81f;
            health = 1.2f;
            CActor::pos = home;
            CEnemy__SetState(this, kEnemyIdle);
        } else if (kind == ENEMY_WARRIOR && state == kEnemyWithPartner) {
            CEnemy__SetState(this, kEnemyIdle);
        }
    }
    return CEnemy::Actor_v22();
}

extern "C" {
// Whether an enemy is a better target than another one, by their kinds. Either can be 0.
int CEnemy__IsBetterTarget(CEnemy* enemy, CEnemy* other)
{
    if (!enemy) return 0;
    if (!other) return 1;
    int rank = EnemyKind__GetTargetRank(enemy->kind);
    return rank > EnemyKind__GetTargetRank(other->kind);
}

// Sets the half size of the collision box and the height of its center above the origin of the enemy.
int CEnemy__SetBox(CEnemy* self, float x, float y, float z, float height)
{
    Vec3f center(0.0f, height, 0.0f);
    self->halfSize.Set(x, y, z);
    self->height = height;
    CSimple__SetBoxSize(self, x, y, z);
    if (height != NO_HEIGHT) {
        self->obbCenterLocal = center;
        SetObbCenter(self, self->obbCenterLocal * self->rot + self->CActor::pos);
    }
}

// The same with a vector; a size of zero changes nothing.
void CEnemy__SetBoxFromVector(CEnemy* self, const Vec3f* halfSize, float height)
{
    Vec3f center;
    ZeroVec(center);
    SetY(center, height);
    if (halfSize->Length() <= 0.0f) return;
    self->halfSize = *halfSize;
    self->height = height;
    CSimple__SetBoxSize(self, halfSize->x, halfSize->y, halfSize->z);
    if (height == NO_HEIGHT) return;
    self->obbCenterLocal = center;
    MoveObbCenter(self);
}

// Rank of an enemy kind as a target, -1 for no enemy.
int EnemyKind__GetTargetRank(int kind)
{
    switch (kind) {
    case ENEMY_HAPPY: return 0;
    case ENEMY_PUFFER: return 1;
    case ENEMY_GRUNT: return 2;
    case ENEMY_IMP: return 3;
    case ENEMY_SHAMAN: return 4;
    case ENEMY_STALKER: return 5;
    case ENEMY_ANGLER: return 6;
    case ENEMY_OCTOPUS: return 7;
    case ENEMY_SPAWNER: return 8;
    case ENEMY_SPIDER: return 9;
    case ENEMY_SPIDER_ANG: return 10;
    case ENEMY_WARRIOR: return 11;
    }
    return -1;
}
}
