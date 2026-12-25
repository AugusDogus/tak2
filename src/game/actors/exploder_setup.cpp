// CExploder, the breakable object: how it is set up from its "exploder_info" settings or from the defaults of its type.
#define OWNS_800898EC
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/events.h"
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
extern char gAttrReader[];              // reader of the level settings
extern const S32 lbl_80407070;          // CProtagonist::pushHint: 2
extern SpawnTypeName lbl_803A0558[];

int FindActorType(const char* name) asm("ActorTypeIdFromName");
Instance* FindInstance(LoadContext* files, const char* name, const char* kind, int searchActors) asm("LoadContext__FindInstanceByName");

void BreakPiece__FindAll(const char* name, BreakPiece** pieces);
void BreakPiece__HideAll(const char* name, BreakPiece** pieces);
}

// Names in the defaults of the types, in writable arrays. The size of the short ones puts them in small data.
extern "C" {
extern char barrelPiece[] asm("lbl_803A0718");                      // "EXBarrelA"
extern char barrelEffect[] asm("lbl_803A0724");                     // "BarrelExp"
extern char barrelSound[] asm("lbl_803A0730");                      // "Barrel_Explode"
extern char barrelSwampEffect[] asm("lbl_803A0740");                // "GCNBarrelExp"
extern char barrelPieceEffect[4] asm("lbl_80405008");               // ""
extern char dummyPiece[] asm("lbl_803A0750");                       // "EXBarrelA"
extern char dummyEffect[] asm("lbl_803A075C");                      // "DummyExp"
extern char dummySound[] asm("lbl_803A0768");                       // "Barrel_Explode"
extern char dummyPieceEffect[4] asm("lbl_80405014");                // ""
extern char smallPillarEffect[] asm("lbl_803A0778");                // "FF_Pillar_Weak_First"
extern char smallPillarPieceEffect[4] asm("lbl_80405020");          // ""
extern char smallPillarSound[4] asm("lbl_80405024");                // ""
extern char mediumPillarEffect[] asm("lbl_803A0790");               // "FF_Pillar_Weak"
extern char mediumPillarPieceEffect[4] asm("lbl_80405030");         // ""
extern char mediumPillarSound[4] asm("lbl_80405034");               // ""
extern char bigPillarPiece[8] asm("lbl_80405040");                  // "Srock"
extern char bigPillarEffect[] asm("lbl_803A07A0");                  // "FF_Pillar_Strong"
extern char bigPillarPieceEffect[4] asm("lbl_80405048");            // ""
extern char bigPillarSound[4] asm("lbl_8040504C");                  // ""
}

// Next setting of the section. As inline functions these would load the arguments in another order.
#define READ_STRING(key) Attr__ReadString(gAttrReader, key, key)
#define READ_INT(key) Attr__ReadInt(gAttrReader, key, key)
#define READ_FLOAT(key) Attr__ReadFloat(gAttrReader, key, key)

static inline Flags Not(const Flags& layers)
{
    Flags r(~layers.v);
    return r;
}

// A switch that is also on when there are no settings to read.
#define READ_SWITCH(member, key)                                                                                         \
    {                                                                                                                    \
        int value = READ_INT(key);                                                                                       \
        if (value == 1 || value == kSettingMissing) member = 1;                                                          \
        else member = 0;                                                                                                 \
    }

CExploder::CExploder() : CMover(*lbl_803C5E7C)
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
int CExploder::Simple_v45()
{
    char* baseName = 0;
    char* baseEffect = 0;
    char* pieceEffect = 0;
    char* sound = 0;
    char* respawnSound = 0;
    char* respawnEffect = 0;
    EventHandler& handler = *this;
    CEventDispatcher__Register((char*)&gEvents, (char*)&handler, EVENT_TO_ACTORS);
    if (!CMover::Simple_v45()) return 0;
    pushHint = lbl_80407070;
    category &= Not(kLayer01000000);
    CFloater__SetStationary(this, 1);
    breakPending = 0;
    breakDelay = 0.0f;
    category |= kLayer00000008;
    chainLayers = kLayer00000020;
    activeLOD = 3;
    if (!CanBeSetUp(this)) return 0;
    if (hasAttributes) {
        hitsLeft = 1;
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "exploder_info");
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
            for (i = 0; lbl_803A0558[i].type != -1 && strcasecmp(lbl_803A0558[i].name, type); i++) {}
            spawnType = lbl_803A0558[i].type;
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
            baseName = barrelPiece;
            baseEffect = barrelEffect;
            if (gWorld->setup->level == LEVEL_ST1D3) baseEffect = barrelSwampEffect;
            sound = barrelSound;
            pieceEffect = barrelPieceEffect;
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
            baseName = dummyPiece;
            baseEffect = dummyEffect;
            sound = dummySound;
            pieceEffect = dummyPieceEffect;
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
            baseEffect = smallPillarEffect;
            pieceEffect = smallPillarPieceEffect;
            sound = smallPillarSound;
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
            Actor_v11(1);
            break;
        case ACTOR_FINAL_BOSS_PILLAR_EXPLODE_MED:
            baseName = 0;
            baseEffect = mediumPillarEffect;
            pieceEffect = mediumPillarPieceEffect;
            sound = mediumPillarSound;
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
            Actor_v11(1);
            break;
        case ACTOR_FINAL_BOSS_PILLAR_EXPLODE_BIG:
            baseName = bigPillarPiece;
            baseEffect = bigPillarEffect;
            pieceEffect = bigPillarPieceEffect;
            sound = bigPillarSound;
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
            Actor_v11(1);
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

int CExploder::Protagonist_v32(CActor* other, Contact* contact) { return 0; }
