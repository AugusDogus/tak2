// CExploder, the breakable object: how it is set up from its "exploder_info" settings or from the defaults of its type.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/events.h"
#include "game/exploder.h"
#include "game/files.h"
#include "game/level.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/world.h"

// Actor type that the setting spawn_type stands for.
struct SpawnTypeName {
    char name[0x34];
    S32 type;               // ActorType, -1 ends the table
};

enum {
    kSettingMissing = 0x7FFFFFFF,       // Attr__ReadInt without settings to read
    kCategory00000400 = 0x400,          // in CStageEntity::category: set if no weapon, blast or special attack breaks it
    kScriptFlag10000000 = 0x10000000    // ts_Actor::scriptFlags
};

extern "C" {
int FindActorType(const char* name) asm("ActorTypeIdFromName");
Instance* FindInstance(LoadContext* files, const char* name, const char* kind, int searchActors) asm("LoadContext__FindInstanceByName");

BreakSound gBreakSounds[kNumBreakSounds] = {
    { "none", "none", 1.0f },
    { "GM-Gate", "g_wood_brk", 1.0f },
    { "EX_Gate", "g_wood_brk", 1.0f },
    { "ENV_cage", "g_bamb_exp", 1.0f },
    { "ENV_BOOM", "g_coco_xpld", 1.0f },
    { "pot", "pot_break", 1.0f },
    { "urnpiece", "pot_break", 1.0f }
};

SpawnTypeName gSpawnTypeNames[] = {
    { "feather", ACTOR_FEATHER },
    { "bluefeather", ACTOR_BLUEFEATHER },
    { "maxfeather", ACTOR_BLUEFEATHER },
    { "ALCMY_Animal", ACTOR_ALCMY_ANIMAL },
    { "ALCMY_Mineral", ACTOR_ALCMY_MINERAL },
    { "ALCMY_Vegetable", ACTOR_ALCMY_VEGETABLE },
    { "dreammana", ACTOR_DREAM_MANA },
    { "", -1 }
};
}

// Six groups of variables that nothing uses. What they were for is not known.
static S16 gUnusedShort1 = -1;
static S32 gUnused1 = -1, gUnused2 = -1;
static S16 gUnusedShort2 = -1;
static S32 gUnused3 = -1, gUnused4 = -1, gUnused5 = -1;
static S16 gUnusedShort3 = -1;
static S32 gUnused6 = -1, gUnused7 = -1, gUnused8 = -1;
static S16 gUnusedShort4 = -1;
static S32 gUnused9 = -1, gUnused10 = -1, gUnused11 = -1;
static S16 gUnusedShort5 = -1;
static S32 gUnused12 = -1, gUnused13 = -1, gUnused14 = -1;
static S16 gUnusedShort6 = -1;
static S32 gUnused15 = -1, gUnused16 = -1;

// Names in the defaults of the types, in writable arrays. The size of the short ones puts them in small data. Nothing uses the ones with "None".
extern "C" {
char gBarrelPiece[] = "EXBarrelA";
char gBarrelEffect[] = "BarrelExp";
char gBarrelSound[] = "Barrel_Explode";
char gBarrelSwampEffect[] = "GCNBarrelExp";
char gBarrelPieceEffect[] = "";
}
static char gBarrelNone[] = "None";
extern "C" {
char gDummyPiece[] = "EXBarrelA";
char gDummyEffect[] = "DummyExp";
char gDummySound[] = "Barrel_Explode";
char gDummyPieceEffect[] = "";
}
static char gDummyNone[] = "None";
extern "C" {
char gSmallPillarEffect[] = "FF_Pillar_Weak_First";
char gSmallPillarPieceEffect[] = "";
char gSmallPillarSound[] = "";
}
static char gSmallPillarNone[] = "None";
extern "C" {
char gMediumPillarEffect[] = "FF_Pillar_Weak";
char gMediumPillarPieceEffect[] = "";
char gMediumPillarSound[] = "";
}
static char gMediumPillarNone[] = "None";
extern "C" {
char gBigPillarPiece[] = "Srock";
char gBigPillarEffect[] = "FF_Pillar_Strong";
char gBigPillarPieceEffect[] = "";
char gBigPillarSound[] = "";
}
static char gBigPillarNone[] = "None";

// The levels of the first game, with a flag that is set from the canyon underground on. Nothing uses the list.
struct Tak1Level {
    char name[28];
    S32 isSecondHalf;
};
static Tak1Level gTak1Levels[] = {
    { "Hub", 0 },
    { "Lok_Training", 0 },
    { "Burial", 0 },
    { "CIsland", 0 },
    { "Canyon", 0 },
    { "TVillage", 0 },
    { "CanyonUnd", 1 },
    { "Tombs", 1 },
    { "MtnTop", 1 },
    { "C2Island", 1 },
    { "CTemple", 1 },
    { "MTop2", 1 },
    { "Sand", 1 },
    { "Hanuma", 1 },
    { "STemple", 1 },
    { "T2Village", 1 },
    { "Snow", 1 },
    { "Spirit", 1 },
    { "Intro", 1 },
    { "CTempleBoss", 1 },
    { "TVillageBoss", 1 },
    { "STempleBoss", 1 },
    { "", 0 }
};
static S32 gUnusedTak1Level = 0;       // nothing uses it either, the name is a guess

// Next setting of the section. As inline functions these would load the arguments in another order.
#define READ_STRING(key) Attr__ReadString(&gAttrReader, key, key)
#define READ_INT(key) Attr__ReadInt(&gAttrReader, key, key)
#define READ_FLOAT(key) Attr__ReadFloat(&gAttrReader, key, key)

// A switch that is also on when there are no settings to read.
#define READ_SWITCH(member, key)                                                                                         \
    {                                                                                                                    \
        int value = READ_INT(key);                                                                                       \
        if (value == 1 || value == kSettingMissing) member = 1;                                                          \
        else member = 0;                                                                                                 \
    }

CExploder::CExploder() : CMover(*kClass_Exploder)
{
    pieces = 0;
    intact = 1;
    hitCount = 0;
    hitsToBreak = 1;
    subType = 0;
    pinata = 0;
    alchemyBush = 0;
    splashDamage = 0;
    rhinoBreaks = 0;
    catapultBreaks = 0;
    catapultStoneBreaks = 0;
    boarBreaks = 0;
    emuBreaks = 0;
    throneBreaks = 0;
    riftBreaks = 0;
    meleeBreaks = 0;
    projectileBreaks = 0;
    acornBreaks = 0;
    exploderBreaks = 0;
    takGrenadeBreaks = 0;
    landingBreaks = 0;
    avatarBreaks = 0;
    spawn = 0;
    spawnType = 0;
    piecesCollide = 0;
    piecesApplyLighting = 0;
    splashRadius = 0.0f;
    splashDamageAmount = 0.0f;
    pieceLifeTime = 1.0f;
    respawnPending = 0;
    respawnTime = 0.0f;
    spawnedActor = 0;
    hitsLeft = 0;
    respawnLeft = 0.0f;
    respawn = 0;
}

CExploder::~CExploder()
{
    while (pieces) {
        BreakPiece* next = pieces->next;
        MemFree(pieces);
        pieces = next;
    }
}

// Has settings of its own, or is of a type with defaults.
static inline int CanBeSetUp(const CExploder* self)
{
    int known = 0;
    if (self->hasAttributes || self->actorType == ACTOR_EXPLODINGBARREL || self->actorType == ACTOR_EXPLODINGDUMMY ||
        self->actorType == ACTOR_TARGET_DUMMY || self->actorType == ACTOR_FINAL_BOSS_PILLAR_EXPLODE_SMALL ||
        self->actorType == ACTOR_FINAL_BOSS_PILLAR_EXPLODE_MED || self->actorType == ACTOR_FINAL_BOSS_PILLAR_EXPLODE_BIG) known = 1;
    return known;
}

// Setup from the settings, or with the defaults of the type when it was not created from a level file.
int CExploder::Setup()
{
    char* baseName = 0;
    char* baseEffect = 0;
    char* pieceEffect = 0;
    char* sound = 0;
    char* respawnSound = 0;
    char* respawnEffect = 0;
    EventHandler& handler = *this;
    CEventDispatcher__Register(&gEvents, &handler, EVENT_TO_ACTORS);
    if (!CMover::Setup()) return 0;
    pushHint = kHintJuggernaut;
    category &= ~kLayer01000000;
    CFloater__SetStationary(this, 1);
    breakPending = 0;
    breakDelay = 0.0f;
    category |= kLayer00000008;
    chainLayers = kLayer00000020;
    activeLOD = 3;
    if (!CanBeSetUp(this)) return 0;
    if (hasAttributes) {
        hitsLeft = 1;
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "exploder_info");
        sound = READ_STRING("sound_name");
        baseName = READ_STRING("base_piece");
        baseEffect = READ_STRING("base_emitter");
        pieceEffect = READ_STRING("piece_emitter");
        piecesCollide = READ_INT("Pieces_Collide") == 1;
        piecesApplyLighting = READ_INT("Pieces_Apply_Lighting") == 1;
        useAsPieceEffect = READ_INT("bUseAsPieceEffect") == 1;
        char* subTypeName = READ_STRING("sub_type");
        subType = 0;
        if (subTypeName) {
            if (strcasecmp(subTypeName, "RR1 - Log Jam A") == 0) {
                subType = EXPLODER_LOG_JAM_A;
                CSimple__SetSurfaceTypeByName(this, "Slow", 1);
                ReadLogJamSettings();
            } else if (strcasecmp(subTypeName, "RR1 - Log Jam B") == 0) {
                subType = EXPLODER_LOG_JAM_B;
                CSimple__SetSurfaceTypeByName(this, "Sand", 1);
                ReadLogJamSettings();
            } else if (strcasecmp(subTypeName, "RR2 - Breakable A") == 0) {
                subType = EXPLODER_RR2_BREAKABLE_A;
                CSimple__SetSurfaceTypeByName(this, "Sand", 1);
                ReadRiver2Settings();
            } else if (strcasecmp(subTypeName, "RR2 - Breakable B") == 0) {
                subType = EXPLODER_RR2_BREAKABLE_B;
                CSimple__SetSurfaceTypeByName(this, "Sand", 1);
                ReadRiver2Settings();
            } else if (strcasecmp(subTypeName, "RR3 - Breakable A") == 0) {
                subType = EXPLODER_RR3_BREAKABLE_A;
                CSimple__SetSurfaceTypeByName(this, "Sand", 1);
                ReadRiver3Settings();
            } else if (strcasecmp(subTypeName, "RR3 - Breakable B") == 0) {
                subType = EXPLODER_RR3_BREAKABLE_B;
                CSimple__SetSurfaceTypeByName(this, "Sand", 1);
                ReadRiver3Settings();
            } else if (strcasecmp(subTypeName, "AnmlTmpl - Natural Bridge") == 0) {
                subType = EXPLODER_NATURAL_BRIDGE;
            } else if (strcasecmp(subTypeName, "RiftKill - Breakable") == 0) {
                subType = EXPLODER_RIFT_KILL;
            }
        }
        splashDamage = READ_INT("splash_damage") == 1;
        if (splashDamage) {
            splashRadius = READ_FLOAT("exploder_splash_radius");
            splashDamageAmount = READ_FLOAT("exploder_splash_damage");
        }
        emuBreaks = READ_INT("Emubreaks") == 1;
        READ_SWITCH(rhinoBreaks, "Rhinobreaks")
        READ_SWITCH(catapultBreaks, "Catapultbreaks")
        READ_SWITCH(catapultStoneBreaks, "CatapultStoneBreaks")
        READ_SWITCH(boarBreaks, "Boarbreaks")
        if (READ_INT("LandingBreaks") == 1) landingBreaks = 1;
        int special = READ_INT("SpecialAttacks");
        if (special == 1 || special == kSettingMissing) {
            specialAttacks = 1;
            specialAttackType = READ_INT("SpecialAttackType");
            hitsToBreak = READ_INT("hits_to_break");
            if (hitsToBreak == kSettingMissing) hitsToBreak = 1;
        } else {
            specialAttacks = 0;
            specialAttackType = -1;
        }
        if (READ_INT("MovesInWorld") == 1) CExploder__SetMovesInWorld(this);
        throneBreaks = READ_INT("Thronebreaks") == 1;
        riftBreaks = READ_INT("Riftbreaks") == 1;
        projectileBreaks = READ_INT("ProjectileBreaks") == 1;
        if (projectileBreaks) acornBreaks = READ_INT("AcornBreaks") == 1;
        meleeBreaks = READ_INT("MeleeBreaks") == 1;
        if (meleeBreaks) {
            hitsToBreak = READ_INT("hits_to_break");
            if (hitsToBreak < 1 || hitsToBreak > 10) hitsToBreak = 1;
        }
        avatarBreaks = READ_INT("Avatarbreaks") == 1;
        if (READ_INT("ExploderBreaks") == 0) {
            exploderBreaks = 0;
        } else {
            exploderBreaks = 1;
            takGrenadeBreaks = 1;
            if (READ_INT("TakGrenadeBreaks") == 0) takGrenadeBreaks = 0;
        }
        pinata = READ_INT("Pinata") == 1;
        if (pinata) {
            meleeBreaks = 1;
            hitsLeft = READ_INT("pinata_number_of_hits");
        } else if (!projectileBreaks) {
            hitsLeft = 1;
        }
        alchemyBush = READ_INT("AlchemyBush") == 1;
        if (alchemyBush) {
            meleeBreaks = 1;
            hitsLeft = READ_INT("bush_number_of_hits");
            AnimScript__LoadActorThread(ts, "environ\\pickups\\AlchemyBush.adb", 0);
            CSimple__RunAIScript(this);
        } else if (!projectileBreaks) {
            hitsLeft = 1;
        }
        pieceLifeTime = READ_FLOAT("piece_life_time");
        if (pieceLifeTime < 0.1f || pieceLifeTime > 10.0f) pieceLifeTime = 1.0f;
        spawn = READ_INT("spawn") == 1;
        if (spawn) {
            const char* type = READ_STRING("spawn_type");
            int i;
            for (i = 0; gSpawnTypeNames[i].type != -1 && strcasecmp(gSpawnTypeNames[i].name, type); i++) {}
            spawnType = gSpawnTypeNames[i].type;
            if (spawnType == -1) spawn = 0;
        }
        respawn = READ_INT("respawn") == 1;
        if (respawn) {
            respawnTime = READ_FLOAT("fRespawnTime");
            respawnEffect = READ_STRING("respawn_partfx");
            respawnSound = READ_STRING("respawn_sound_name");
            respawnLeft = 0.0f;
            respawnPending = 0;
            spawnedActor = 0;
        }
    } else {
        switch (actorType) {
        case ACTOR_EXPLODINGBARREL:
            baseName = gBarrelPiece;
            baseEffect = gBarrelEffect;
            if (gWorld->setup->level == LEVEL_ST1D3) baseEffect = gBarrelSwampEffect;
            sound = gBarrelSound;
            pieceEffect = gBarrelPieceEffect;
            splashRadius = 5.0f;
            splashDamageAmount = 0.2f;
            splashDamage = 1;
            meleeBreaks = 1;
            throneBreaks = 1;
            projectileBreaks = 1;
            rhinoBreaks = 1;
            boarBreaks = 1;
            piecesCollide = 1;
            piecesApplyLighting = 1;
            exploderBreaks = 1;
            takGrenadeBreaks = 1;
            riftBreaks = 1;
            landingBreaks = 1;
            specialAttacks = 1;
            catapultBreaks = 1;
            catapultStoneBreaks = 1;
            CExploder__SetMovesInWorld(this);
            break;
        case ACTOR_EXPLODINGDUMMY:
            baseName = gDummyPiece;
            baseEffect = gDummyEffect;
            sound = gDummySound;
            pieceEffect = gDummyPieceEffect;
            splashRadius = 5.0f;
            splashDamageAmount = 0.2f;
            splashDamage = 1;
            meleeBreaks = 1;
            throneBreaks = 1;
            projectileBreaks = 1;
            rhinoBreaks = 1;
            boarBreaks = 1;
            piecesCollide = 1;
            piecesApplyLighting = 1;
            exploderBreaks = 1;
            takGrenadeBreaks = 1;
            riftBreaks = 0;
            landingBreaks = 0;
            specialAttacks = 1;
            catapultBreaks = 1;
            catapultStoneBreaks = 1;
            CExploder__SetMovesInWorld(this);
            break;
        case ACTOR_TARGET_DUMMY:
            onGround = 0;
            ts->scriptFlags &= ~kScriptFlag10000000;
            gravity = 0.0f;
            CExploder__SetMovesInWorld(this);
            break;
        case ACTOR_FINAL_BOSS_PILLAR_EXPLODE_SMALL:
            baseName = 0;
            baseEffect = gSmallPillarEffect;
            pieceEffect = gSmallPillarPieceEffect;
            sound = gSmallPillarSound;
            splashRadius = 5.0f;
            splashDamageAmount = 0.2f;
            pieceLifeTime = 8.5f;
            splashDamage = 0;
            meleeBreaks = 1;
            throneBreaks = 1;
            projectileBreaks = 1;
            rhinoBreaks = 1;
            boarBreaks = 1;
            piecesCollide = 1;
            piecesApplyLighting = 1;
            exploderBreaks = 1;
            takGrenadeBreaks = 1;
            riftBreaks = 1;
            landingBreaks = 1;
            specialAttacks = 1;
            hitsToBreak = 0;
            catapultBreaks = 1;
            catapultStoneBreaks = 1;
            Hide(1);
            break;
        case ACTOR_FINAL_BOSS_PILLAR_EXPLODE_MED:
            baseName = 0;
            baseEffect = gMediumPillarEffect;
            pieceEffect = gMediumPillarPieceEffect;
            sound = gMediumPillarSound;
            splashRadius = 5.0f;
            splashDamageAmount = 0.2f;
            pieceLifeTime = 2.5f;
            splashDamage = 0;
            meleeBreaks = 1;
            throneBreaks = 1;
            projectileBreaks = 1;
            rhinoBreaks = 1;
            boarBreaks = 1;
            piecesCollide = 1;
            piecesApplyLighting = 1;
            exploderBreaks = 1;
            takGrenadeBreaks = 1;
            riftBreaks = 1;
            landingBreaks = 1;
            specialAttacks = 1;
            hitsToBreak = 0;
            catapultBreaks = 1;
            catapultStoneBreaks = 1;
            Hide(1);
            break;
        case ACTOR_FINAL_BOSS_PILLAR_EXPLODE_BIG:
            baseName = gBigPillarPiece;
            baseEffect = gBigPillarEffect;
            pieceEffect = gBigPillarPieceEffect;
            sound = gBigPillarSound;
            splashRadius = 5.0f;
            splashDamageAmount = 0.2f;
            splashDamage = 0;
            meleeBreaks = 1;
            throneBreaks = 1;
            projectileBreaks = 1;
            rhinoBreaks = 1;
            boarBreaks = 1;
            piecesCollide = 1;
            piecesApplyLighting = 1;
            exploderBreaks = 1;
            takGrenadeBreaks = 1;
            riftBreaks = 1;
            landingBreaks = 1;
            specialAttacks = 1;
            hitsToBreak = 0;
            pieceLifeTime = 2.5f;
            catapultBreaks = 1;
            catapultStoneBreaks = 1;
            Hide(1);
            break;
        default:
            return 0;
        }
    }
    memset(basePiece, 0, sizeof(basePiece));
    memset(baseEmitter, 0, sizeof(baseEmitter));
    memset(pieceEmitter, 0, sizeof(pieceEmitter));
    memset(soundName, 0, sizeof(soundName));
    memset(respawnSoundName, 0, sizeof(respawnSoundName));
    memset(respawnPartfx, 0, sizeof(respawnPartfx));
    if (baseName) strcpy(basePiece, baseName);
    if (sound) strcpy(soundName, sound);
    if (baseEffect) strcpy(baseEmitter, baseEffect);
    if (pieceEffect) strcpy(pieceEmitter, pieceEffect);
    if (respawnEffect) strcpy(respawnPartfx, respawnEffect);
    if (respawnSound) strcpy(respawnSoundName, respawnSound);
    if (FindActorType(name) != ACTOR_RIFT_KILL_FLOATER_DELAY) BreakPiece__FindAll(basePiece, &pieces);
    else BreakPiece__HideAll(basePiece, &pieces);
    if (!specialAttacks && !meleeBreaks && !projectileBreaks && !exploderBreaks && !catapultStoneBreaks) category.v |= kCategory00000400;
    return 1;
}

extern "C" {
// Script Exploder__SetupPieces: other pieces, in front of those it has.
void CExploder__SetupPieces(CExploder* self, const char* name)
{
    memset(self->basePiece, 0, sizeof(self->basePiece));
    if (name) {
        strcpy(self->basePiece, name);
        BreakPiece__FindAll(self->basePiece, &self->pieces);
    }
}

// Script Exploder__SetupParticles.
void CExploder__SetupParticles(CExploder* self, const char* baseEmitter, const char* pieceEmitter)
{
    memset(self->baseEmitter, 0, sizeof(self->baseEmitter));
    memset(self->pieceEmitter, 0, sizeof(self->pieceEmitter));
    if (baseEmitter) strcpy(self->baseEmitter, baseEmitter);
    if (pieceEmitter) strcpy(self->pieceEmitter, pieceEmitter);
}

// Script Exploder__SetupSound.
void CExploder__SetupSound(CExploder* self, const char* name)
{
    memset(self->soundName, 0, sizeof(self->soundName));
    if (name) strcpy(self->soundName, name);
}

// Script Exploder__SetSpecialAttack: the special attack that breaks it, -1 for none.
void CExploder__SetSpecialAttack(CExploder* self, int type)
{
    if (type == -1) {
        self->specialAttacks = 0;
    } else {
        self->specialAttacks = 1;
        self->specialAttackType = type;
    }
    self->category.v &= ~kCategory00000400;
}
}

// Model of one of the floaters that a river breakable leaves. The six models of a river have the numbers from first on.
#define READ_FLOATER(slot, key, river, first)                                                                            \
    {                                                                                                                    \
        const char* name = READ_STRING(key);                                                                             \
        riverFloaters[slot] = 0;                                                                                         \
        if (name) {                                                                                                      \
            if (strcasecmp(name, river "_FloaterA") == 0) riverFloaters[slot] = first;                                   \
            else if (strcasecmp(name, river "_FloaterA_Dark") == 0) riverFloaters[slot] = first + 1;                     \
            else if (strcasecmp(name, river "_FloaterB") == 0) riverFloaters[slot] = first + 2;                          \
            else if (strcasecmp(name, river "_FloaterB_Dark") == 0) riverFloaters[slot] = first + 3;                     \
            else if (strcasecmp(name, river "_FloaterC") == 0) riverFloaters[slot] = first + 4;                          \
            else if (strcasecmp(name, river "_FloaterC_Dark") == 0) riverFloaters[slot] = first + 5;                     \
        }                                                                                                                \
    }

// Floaters of River Run 1.
int CExploder::ReadLogJamSettings()
{
    spawnFloaters = READ_INT("spawn_floaters") == 1;
    riverFloaterLifespan = READ_FLOAT("river_floater_lifespan");
    riverFloatersCollide = READ_INT("river_floaters_collide") == 1;
    READ_FLOATER(0, "river_floater_1", "RR1", 1)
    READ_FLOATER(1, "river_floater_2", "RR1", 1)
    READ_FLOATER(2, "river_floater_3", "RR1", 1)
    READ_FLOATER(3, "river_floater_4", "RR1", 1)
    READ_FLOATER(4, "river_floater_5", "RR1", 1)
    return 1;
}

// Floaters of River Run 2.
int CExploder::ReadRiver2Settings()
{
    spawnFloaters = READ_INT("spawn_floaters") == 1;
    riverFloaterLifespan = READ_FLOAT("river_floater_lifespan");
    riverFloatersCollide = READ_INT("river_floaters_collide") == 1;
    READ_FLOATER(0, "river_floater_1", "RR2", 7)
    READ_FLOATER(1, "river_floater_2", "RR2", 7)
    READ_FLOATER(2, "river_floater_3", "RR2", 7)
    READ_FLOATER(3, "river_floater_4", "RR2", 7)
    READ_FLOATER(4, "river_floater_5", "RR2", 7)
    return 1;
}

// Floaters of River Run 3.
int CExploder::ReadRiver3Settings()
{
    spawnFloaters = READ_INT("spawn_floaters") == 1;
    riverFloaterLifespan = READ_FLOAT("river_floater_lifespan");
    riverFloatersCollide = READ_INT("river_floaters_collide") == 1;
    READ_FLOATER(0, "river_floater_1", "RR3", 13)
    READ_FLOATER(1, "river_floater_2", "RR3", 13)
    READ_FLOATER(2, "river_floater_3", "RR3", 13)
    READ_FLOATER(3, "river_floater_4", "RR3", 13)
    READ_FLOATER(4, "river_floater_5", "RR3", 13)
    return 1;
}

// The pieces come from the current heap, ~CExploder frees them.
struct HeapBreakPiece : BreakPiece {
    void* operator new(unsigned size) { return MemAlloc(size, 8); }
};

extern "C" {
// Finds the instances of the level called name0, name1, ..., hides them and puts them in front of the list. A single
// missing number is skipped, two in a row end the search.
void BreakPiece__FindAll(const char* name, BreakPiece** pieces)
{
    int done = 0;
    int number = 0;
    char numbered[56];
    do {
        sprintf(numbered, "%s%d", name, number++);
        Instance* instance = FindInstance(&gDataPath, numbered, 0, 0);
        if (!instance) {
            sprintf(numbered, "%s%d", name, number++);
            instance = FindInstance(&gDataPath, numbered, 0, 0);
            if (!instance) done = 1;
        }
        if (instance) {
            BreakPiece* piece = new HeapBreakPiece;
            if (piece) {
                piece->model = instance;
                piece->next = *pieces;
                piece->debris = 0;
                *pieces = piece;
                piece->offset = instance->mtx.Pos();
                instance->flags |= kInstanceHidden;
            }
        }
    } while (!done);
}

// Only hides these instances: the object gets no pieces.
void BreakPiece__HideAll(const char* name, BreakPiece** pieces)
{
    int done = 0;
    int number = 0;
    char numbered[56];
    do {
        sprintf(numbered, "%s%d", name, number);
        number++;
        Instance* instance = FindInstance(&gDataPath, numbered, 0, 0);
        if (!instance) {
            sprintf(numbered, "%s%d", name, number);
            number++;
            instance = FindInstance(&gDataPath, numbered, 0, 0);
            if (!instance) done = 1;
        }
        if (instance) instance->flags |= kInstanceHidden;
    } while (!done);
}
}

int CExploder::TryGrab(CActor* other, Contact* contact) { return 0; }

#undef READ_STRING
#undef READ_INT
#undef READ_FLOAT
