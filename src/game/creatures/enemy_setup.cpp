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
extern F32 lbl_804050C8;                // an enemy that is this far below its home has fallen off
extern Color lbl_804050CC;              // colour of an eye glow that is off

ModelRef* LoadModel(LoadContext* context, const char* name, int, int) asm("LoadModelDBL");
int Particle_SetColor(unsigned id, Color color) asm("fn_80291AAC");
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

CEnemy::CEnemy() : CFighter(kClass_Enemy[0]), hitBy(8, 8)
{
    // The elements of trails and of an array after it have a constructor that does nothing.
    int i;
    for (i = 4; i != -1; i--) {}
    for (i = 4; i != -1; i--) {}
    unk_AC8 = 0;
    loopSounds[0] = 0;
    loopSounds[1] = 0;
    group = 0;
    unk_A78 = 0;
    eyeGlow[0] = 0;
    eyeGlow[1] = 0;
    EnemyHit* lastHit = &hit;   // taken here for the order of the address computations
    ZeroVec(halfSize);
    memset(lastHit, 0, sizeof(EnemyHit));
    memset(happySpawner, 0, 50);
    memset(patrolPath, 0, 50);
    wantedSpeed = 0.0f;
    unk_820 = 0;
    holding = 0;
    unk_A1C = 0;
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
    fn_800D2E30(this, 0.0f);
    int i;
    for (i = 0; i < 5; i++)
        if (trails[i] != 0) fn_80287308(trails[i]);
    for (i = 0; i < 2; i++)
        if (eyeGlow[i] != 0) Particle__KillOwned(eyeGlow[i], 0);
    if (kind == ENEMY_PUFFER && holding) {
        CWorld* world = gWorld;
        GetPlayer(world, 0)->headScale = 1.0f;
        GetPlayer(world, 0)->headScaleRest = 1.0f;
        CAvatar* avatar = GetPlayer(world, 0);
        StepHeadScale(avatar);
        char* head = fn_8023B9F8(avatar, "head");
        if (head != 0) fn_802AD470(head, avatar->headScale);
    }
    if (group != 0) fn_800B64D0((char*)this);
    if (unk_820 != 0) unk_820 = 0;
    SfxLoop_Stop(&loopSounds[0]);
    SfxLoop_Stop(&loopSounds[1]);
    if (effects[0] != 0) ParticleEmitter_Kill((void*)effects[0]);
    if (effects[1] != 0) ParticleEmitter_Kill((void*)effects[1]);
}

static inline void SetScale(CEnemy* self, Vec3f& v, float scale)
{
    v.z = v.y = v.x = scale;
    fn_802068F8((char*)self, &v);
}

// Setup: reads the settings, loads the animations, and attaches the shield of a grunt, the mana of anglers and the eye glow.
int CEnemy::Simple_v45()
{
    category |= kLayer00000800;
    int ok = CFighter::Simple_v45();
    if (gWorld->setup->level == LEVEL_ARENA) lbl_804050C8 = 50.0f;
    else lbl_804050C8 = 250.0f;
    EventHandler& handler = *this;
    CEventDispatcher_Register((char*)&gEvents, (char*)&handler, EVENT_TO_ACTORS);
    if (ok != 0) {
        fn_800B4DAC((char*)this);
        if (startInactive != 0) {
            Actor_v11(1);
            fn_80252418(this);
        }
        Vec3f v;
        if (randomScale != 0) {
            Vec3f& s = v;
            s.x = RANDOM(0.85f, 1.25f);
            s.y = RANDOM(0.85f, 1.25f);
            s.z = s.x;
            fn_802068F8((char*)this, &s);
        } else {
            SetScale(this, v, 1.0f);
        }
        if (kind == ENEMY_HAPPY && patrol != 0) SetScale(this, v, scaleHappy);
        fn_800B6374((char*)this);
        if (kind == ENEMY_NONE) return 0;
        unk_8F0 = 0;
        fn_8023B764(this, lbl_803A13B0[kind].path, lbl_803A13B0[kind].animations, lbl_803A13B0[kind].animScript,
                    lbl_803A13B0[kind].scriptEntry, 0, 0xFFFF);
        stateLocked = 0;
        CEnemy_SetState(this, 0);
        event = -1;
        unk_948 = -1.0f;
        partner = 0;
        moveOn = 0;
        turnOn = 0;
        busySince = 0.0f;
        busy = 0;
        busyUntil = 0.0f;
        int bone;
        if (kind == ENEMY_ANGLER) bone = CActor_GetBoneMatrixAlt(this, "neck6");
        else if (kind == ENEMY_SPIDER_ANG) bone = CActor_GetBoneMatrixAlt(this, "neck5");
        else bone = CActor_GetBoneMatrixAlt(this, "shield");
        if (bone != 0) {
            int hasShield = fn_800B6218((char*)this);
            if (hasShield != 0 || kind == ENEMY_ANGLER || kind == ENEMY_SPIDER_ANG) {
                Vec3f angles;
                angles.x = 0.0f;
                angles.y = 0.0f;
                angles.z = 0.0f;
                v = CActor_GetBonePos(this, bone);
                switch (kind) {
                case ENEMY_GRUNT: {
                    ModelRef* ref = LoadModel(&gDataPath, "TikimenGrunt_Shield", 0, 0);
                    angles.z = Rad(45.0f);
                    Model* model = ref->model;
                    shieldModel = fn_80285C44(model, this, fn_8023B9D0(this, bone), 0.0f, &angles, 0.0f);
                    break;
                }
                case ENEMY_ANGLER:
                case ENEMY_SPIDER_ANG: {
                    Model* model = LoadModel(&gDataPath, "DreamMana", 0, 0)->model;
                    shieldModel = fn_80285C44(model, this, fn_8023B9D0(this, bone), 0.7f, &angles, 0.0f);
                    trails[0] = (void*)fn_80286054("NMHappyBallTrail", (char*)this, fn_8023B9D0(this, bone), 0.0f, 1.0f);
                    break;
                }
                }
            } else {
                shieldModel = 0;
            }
        } else {
            shieldModel = 0;
        }
        fn_800B5C74((char*)this);
        light.baseAmbient = fn_8028AC10();
        fn_8023C384(this, 1);
        unk_AC4 = 0;
        if (kind == ENEMY_GRUNT) {
            lbl_804050C4 = CActor_GetBoneMatrixAlt(this, "brow");
            eyeGlowOn = 1;
            int i;
            for (i = 0; i < 2; i++) {
                eyeGlow[i] = (void*)fn_8028DAB4("WoodyEyeGlow", 0, 0, 0, 0, 0, 0, 1.0f, 1.0f);
                if (eyeGlow[i] == 0) eyeGlowOn = 0;
            }
            if (eyeGlowOn == 0) {
                for (i = 0; i < 2; i++)
                    if (eyeGlow[i] != 0) Particle__KillOwned(eyeGlow[i], 0);
            }
            if (eyeGlowOn != 0) {
                Particle_SetColor((unsigned)(void*)eyeGlow[0], lbl_804050CC);
                Particle_SetColor((unsigned)(void*)eyeGlow[1], lbl_804050CC);
                unk_AD8 = 0;
            }
        }
        if (kind == ENEMY_HAPPY) event = 0;
        fn_800CA9FC((char*)this, 0.0f, 0.0f, 0.0f, 0.0f);
        holding = 0;
    }
    fn_800B83D0((char*)this);
    return ok;
}

void CEnemy::Actor_v12() { CFighter::Actor_v12(); }
