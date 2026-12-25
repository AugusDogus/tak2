// CEnemy: constructor, destructor and setup from the settings of the level.
#define OWNS_800B0C60
#include "game/functions.h"
#include "game/avatar.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/model.h"
#include "game/world.h"
#include "math/color.h"

// Files of an EnemyKind.
struct EnemyModel {
    const char* title;
    const char* name;
    const char* path;                   // 0x08
    const char* animations;             // 0x0C, .mdb file
    const char* animScript;             // 0x10, .sdb file
    U16 scriptEntry;                    // 0x14, where the script starts
    U16 unk_16;
};
SIZE_CHECK(EnemyModel, 0x18);

extern "C" {
extern EnemyModel lbl_803A13B0[];       // by EnemyKind
extern S32 lbl_80405F88;                // random seed
extern U8 lbl_804050C4;                 // bone "brow" of the grunts, between the glowing eyes
extern F32 gEnemyFallLimit;                // an enemy that is this far below its home has fallen off
extern Color lbl_804050CC;              // colour of an eye glow that is off

ModelRef* LoadModel(LoadContext* context, const char* name, int, int) asm("LoadModelDBL");
int Particle_SetColor(unsigned id, Color color) asm("Particle__SetOwnedColor");
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

CEnemy::CEnemy() : CFighter(kClass_Enemy[0]), hitBy(8, 8)
{
    // The elements of trails and of an array after it have a constructor that does nothing.
    int i;
    for (i = 4; i != -1; i--) {}
    for (i = 4; i != -1; i--) {}
    madeBySpawner = 0;
    loopSounds[0] = 0;
    loopSounds[1] = 0;
    group = 0;
    pieces = 0;
    eyeGlow[0] = 0;
    eyeGlow[1] = 0;
    EnemyHit* lastHit = &hit;   // taken here for the order of the address computations
    ZeroVec(halfSize);
    memset(lastHit, 0, sizeof(EnemyHit));
    memset(happySpawner, 0, 50);
    memset(patrolPath, 0, 50);
    wantedSpeed = 0.0f;
    spawner = 0;
    holding = 0;
    effectsShown = 0;
}

// One step of the spring of the avatar's head size, which starts again at a small size when it overshoots.
static inline void StepHeadScale(CAvatar* avatar)
{
    float zero = 0.0f;   // not used, but fixes the order of the constants
    avatar->headScaleSpeed += (avatar->headScale - avatar->headScaleRest) * -0.2f + avatar->headScaleSpeed * -0.1f;
    avatar->headScale += avatar->headScaleSpeed;
    if (avatar->headScale >= 8.0f) {
        avatar->headScaleRest = 0.1f;
        avatar->headScale = 0.1f;
        avatar->headScaleSpeed = 0.0f;
    }
}

static inline CAvatar* GetPlayer(CWorld* world, U32 i) { return i < world->numPlayers ? (CAvatar*)world->players[i] : 0; }

// A puffer that goes while it holds the avatar gives it back its normal head.
CEnemy::~CEnemy()
{
    CEnemy__ReleaseBodyParts(this, 0.0f);
    int i;
    for (i = 0; i < 5; i++)
        if (trails[i] != 0) Attacher__FreeById(trails[i]);
    for (i = 0; i < 2; i++)
        if (eyeGlow[i] != 0) Particle__KillOwned(eyeGlow[i], 0);
    if (kind == ENEMY_PUFFER && holding) {
        CWorld* world = gWorld;
        GetPlayer(world, 0)->headScale = 1.0f;
        GetPlayer(world, 0)->headScaleRest = 1.0f;
        CAvatar* avatar = GetPlayer(world, 0);
        StepHeadScale(avatar);
        char* head = CActor__GetBoneByName(avatar, "head");
        if (head != 0) Bone__SetScale(head, avatar->headScale);
    }
    if (group != 0) CEnemy__LeaveGroup((char*)this);
    if (spawner != 0) spawner = 0;
    SfxLoop__Stop(&loopSounds[0]);
    SfxLoop__Stop(&loopSounds[1]);
    if (effects[0] != 0) ParticleEmitter__Kill((void*)effects[0]);
    if (effects[1] != 0) ParticleEmitter__Kill((void*)effects[1]);
}

static inline void SetScale(CEnemy* self, Vec3f& v, float scale)
{
    v.z = v.y = v.x = scale;
    CSimple__SetSourceScale(self, &v);
}

// Setup: reads the settings, loads the animations, and attaches the shield of a grunt, the mana of anglers and the eye glow.
int CEnemy::Simple_v45()
{
    category |= kLayer00000800;
    int ok = CFighter::Simple_v45();
    if (gWorld->setup->level == LEVEL_ARENA) gEnemyFallLimit = 50.0f;
    else gEnemyFallLimit = 250.0f;
    EventHandler& handler = *this;
    CEventDispatcher__Register((char*)&gEvents, (char*)&handler, EVENT_TO_ACTORS);
    if (ok != 0) {
        CEnemy__ReadSettings((char*)this);
        if (startInactive != 0) {
            Actor_v11(1);
            CProtagonist__DisableCollision(this);
        }
        Vec3f v;
        if (randomScale != 0) {
            Vec3f& s = v;
            s.x = RANDOM(0.85f, 1.25f);
            s.y = RANDOM(0.85f, 1.25f);
            s.z = s.x;
            CSimple__SetSourceScale(this, &s);
        } else {
            SetScale(this, v, 1.0f);
        }
        if (kind == ENEMY_HAPPY && patrol != 0) SetScale(this, v, scaleHappy);
        CEnemy__JoinGroup((char*)this);
        if (kind == ENEMY_NONE) return 0;
        eagle = 0;
        CActor__LoadMotionFrom(this, lbl_803A13B0[kind].path, lbl_803A13B0[kind].animations, lbl_803A13B0[kind].animScript,
                    lbl_803A13B0[kind].scriptEntry, 0, 0xFFFF);
        stateLocked = 0;
        CEnemy__SetState(this, 0);
        event = -1;
        stateValue = -1.0f;
        partner = 0;
        moveOn = 0;
        turnOn = 0;
        busySince = 0.0f;
        busy = 0;
        busyUntil = 0.0f;
        int bone;
        if (kind == ENEMY_ANGLER) bone = CActor__GetBoneMatrixAlt(this, "neck6");
        else if (kind == ENEMY_SPIDER_ANG) bone = CActor__GetBoneMatrixAlt(this, "neck5");
        else bone = CActor__GetBoneMatrixAlt(this, "shield");
        if (bone != 0) {
            int hasShield = CEnemy__HasShield((char*)this);
            if (hasShield != 0 || kind == ENEMY_ANGLER || kind == ENEMY_SPIDER_ANG) {
                Vec3f angles;
                angles.x = 0.0f;
                angles.y = 0.0f;
                angles.z = 0.0f;
                v = CActor__GetBonePos(this, bone);
                switch (kind) {
                case ENEMY_GRUNT: {
                    ModelRef* ref = LoadModel(&gDataPath, "TikimenGrunt_Shield", 0, 0);
                    angles.z = Rad(45.0f);
                    Model* model = ref->model;
                    shieldModel = Attacher__AttachModelToBone(model, this, CActor__GetBoneById(this, bone), 0.0f, &angles, 0.0f);
                    break;
                }
                case ENEMY_ANGLER:
                case ENEMY_SPIDER_ANG: {
                    Model* model = LoadModel(&gDataPath, "DreamMana", 0, 0)->model;
                    shieldModel = Attacher__AttachModelToBone(model, this, CActor__GetBoneById(this, bone), 0.7f, &angles, 0.0f);
                    trails[0] = (void*)Attacher__AttachEmitterToBone("NMHappyBallTrail", (char*)this, CActor__GetBoneById(this, bone), 0.0f, 1.0f);
                    break;
                }
                }
            } else {
                shieldModel = 0;
            }
        } else {
            shieldModel = 0;
        }
        CEnemy__TakeWeapon((char*)this);
        light.baseAmbient = SceneLights__GetAmbientColor();
        CActor__SetLightSource(this, 1);
        keepMoving = 0;
        if (kind == ENEMY_GRUNT) {
            lbl_804050C4 = CActor__GetBoneMatrixAlt(this, "brow");
            hasEyeGlow = 1;
            int i;
            for (i = 0; i < 2; i++) {
                eyeGlow[i] = (void*)Particle__SpawnOwned("WoodyEyeGlow", 0, 0, 0, 0, 0, 0, 1.0f, 1.0f);
                if (eyeGlow[i] == 0) hasEyeGlow = 0;
            }
            if (hasEyeGlow == 0) {
                for (i = 0; i < 2; i++)
                    if (eyeGlow[i] != 0) Particle__KillOwned(eyeGlow[i], 0);
            }
            if (hasEyeGlow != 0) {
                Particle_SetColor((unsigned)(void*)eyeGlow[0], lbl_804050CC);
                Particle_SetColor((unsigned)(void*)eyeGlow[1], lbl_804050CC);
                eyeGlowShown = 0;
            }
        }
        if (kind == ENEMY_HAPPY) event = 0;
        CEnemy__StartSwing((char*)this, 0.0f, 0.0f, 0.0f, 0.0f);
        holding = 0;
    }
    CEnemy__UpdateState((char*)this);
    return ok;
}

void CEnemy::Actor_v12() { CFighter::Actor_v12(); }
