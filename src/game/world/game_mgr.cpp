// CGameMgr, the application of the game: construction, destruction and the settings it gives to the engine.
#include "game/functions.h"
#include "game/actor.h"
#include "game/exploder.h"
#include "game/fighter.h"
#include "game/plant.h"
#include "game/trigger_box.h"
#include "game/vol_trigger.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/text.h"
#include "game/world.h"

extern "C" {
extern S32 gMoviesInSubdirs;                // movies lie in directories named by their first letter
}

// Blocks of one size that a heap was to keep ready. Both tables end with a row of zeros. MemPool__Create ignores them.
struct HeapPool {
    U16 blockSize;
    U16 count;
    S32 unk_04[4];
};

#include "game/data/built_in_files.h"

// Their contents come from the owner's main.dol at build time ("extract" in config.yml).
U8 kKaravanDatabase[sizeof(PackedKaravanDatabase)] __attribute__((aligned(32))) = {
#include "game/data/karavan_dbl.inc"
};
U8 kKaravanFont[sizeof(FontFile)] __attribute__((aligned(32))) = {
#include "game/data/karavan_fnt.inc"
};
U8 kSaveIcon[sizeof(SaveBannerFile)] __attribute__((aligned(32))) = {
#include "game/data/jjgcn_ico.inc"
};

extern "C" {
// The levels, by LevelId. The bits 1, 2 and 4 of the flags have no known use.
LevelInfo gLevels[] = {
    { LEVEL_ST1N1, "ST1N1", "Tak's Dream", "ST1N1", LEVEL_TAK_DEPART, 1, 1, 2, 0x7, 0, 10.0f, 0, 0 },
    { LEVEL_ST1D1, "ST1D1", "Wetstone Lake", "ST1D1", LEVEL_ST1RR1, 1, 1, 0, 0x7, 0, 14.5f, 0, 1 },
    { LEVEL_ST1RR1, "ST1RR1", "Bedlam Falls", "ST1RR1", LEVEL_ST1N2, 1, 1, 0, 0x7 | LEVEL_RIVER, 0, 12.0f, 1, 1 },
    { LEVEL_ST1N2, "ST1N2", "Dream's Return", "ST1N2", LEVEL_ST1D2, 1, 1, 2, 0x3, 0, 9.0f, 1, 0 },
    { LEVEL_ST1D2, "ST1D2", "Greenheart Forest", "ST1D2", LEVEL_ST1N3, 1, 1, 0, 0x3, 0, 17.0f, 1, 1 },
    { LEVEL_ST1N3, "ST1N3", "Tower Approach", "ST1N3", LEVEL_ARENA, 1, 1, 2, 0x3, 0, 10.0f, 3, 0 },
    { LEVEL_ST1D3, "ST1D3", "Gloomleaf Swamp", "ST1D3", LEVEL_ST1RR2, 1, 1, 0, 0x7, 0, 12.0f, 4, 2 },
    { LEVEL_ARENA, "ARENA", "Woody Arena", "Arena", LEVEL_ST1D3, 1, 1, 0, 0x3 | LEVEL_TRACKS, 0, 15.5f, 3, 0 },
    { LEVEL_ST1RR2, "ST1RR2", "Silverfin River", "ST1RR2", LEVEL_ST1N4, 1, 1, 0, 0x3 | LEVEL_RIVER, 0, 14.5f, 6, 1 },
    { LEVEL_ST1N4, "ST1N4", "Pandemonium Gates", "ST1N4", LEVEL_PLNTRM1A, 1, 1, 5, 0x7 | LEVEL_TRACKS, 0, 12.0f, 6, 0 },
    { LEVEL_PLNTRM1A, "PLNTRM1A", "Skyrock Crater", "Plntrm1A", LEVEL_PLNTRM1B, 1, 1, 0, 0x3, 0, 16.0f, 6, 1 },
    { LEVEL_PLNTRM1B, "PLNTRM1B", "Planetarium", "Plntrm1B", LEVEL_DRMTWR, 1, 1, 0, 0x7, 0, 15.5f, 7, 0 },
    { LEVEL_DRMTWR, "DRMTWR", "The Dream Guardian", "", LEVEL_ST2MJINT, 1, 1, 0, 0x3, 0, 11.0f, 8, 0 },
    { LEVEL_ST2MJINT, "ST2MJINT", "Moon Juju Interlude", "", LEVEL_ANMLTMPL, 1, 1, 0, 0x3, 0, 9.0f, 7, 0 },
    { LEVEL_ANMLTMPL, "ANMLTMPL", "Pachyderm Shrine", "AnmlTmpl", LEVEL_ST2RAA, 1, 1, 0, 0x3, 0, 17.0f, 7, 1 },
    { LEVEL_ST2RAA, "ST2RAA", "Gyre Mountain", "St2RAa", LEVEL_ST2RWA, 1, 1, 0, 0x3 | LEVEL_TRACKS, 0, 13.0f, 8, 0 },
    { LEVEL_ST2RWA, "ST2RWA", "Pachyderm Rift", "", LEVEL_ST2RAB, 1, 1, 0, 0x3, 0, 15.5f, 8, 0 },
    { LEVEL_ST2RAB, "ST2RAB", "Hotfoot Springs", "St2RAb", LEVEL_ST2RWB, 1, 1, 0, 0x3, 0, 10.0f, 8, 1 },
    { LEVEL_ST2RWB, "ST2RWB", "Gyre Mountain Rift", "", LEVEL_ST2RWC, 1, 1, 0, 0x3, 0, 16.5f, 8, 0 },
    { LEVEL_ST2RWC, "ST2RWC", "Hotfoot Rift", "", LEVEL_ANMLPZZL, 1, 1, 0, 0x3, 0, 15.0f, 8, 0 },
    { LEVEL_ANMLPZZL, "ANMLPZZL", "The Wanderlands", "ANMLPZZL", LEVEL_ST2RR3, 1, 1, 0, 0x3, 0, 16.5f, 8, 0 },
    { LEVEL_ST2RR3, "ST2RR3", "Rift River", "ST2RR3", LEVEL_DRMFORT, 1, 1, 2, 0x3 | LEVEL_RIVER, 0, 9.0f, 8, 0 },
    { LEVEL_DRMFORT, "DRMFORT", "Dream Fortress", "", LEVEL_FINAL, 1, 1, 0, 0x3, 0, 12.5f, 8, 0 },
    { LEVEL_FINAL, "FINAL", "Tlaloc's Sanctuary", "BOSS_TL1", LEVEL_TAK2_END, 1, 1, 0, 0x3, 0, 14.0f, 8, 0 },
    { LEVEL_D_PHNX, "d_phnx", "Phoenix Fight", "dink_01", LEVEL_INTRO, 1, 1, 0,
      0x7 | LEVEL_SPLIT_SCREEN | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK | LEVEL_ALWAYS_UNLOCKED, 0, 11.5f, 8, 0 },
    { LEVEL_D_SNOW, "d_Snow", "Snowboard Race", "dink_02", LEVEL_INTRO, 1, 1, 0,
      0x7 | LEVEL_SPLIT_SCREEN | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK | LEVEL_ALWAYS_UNLOCKED, "snow", 14.5f, 8, 0 },
    { LEVEL_D_SANDAIR, "d_SandAir", "Sandboard Trick Score", "dink_04", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_SPLIT_SCREEN | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK | LEVEL_ALWAYS_UNLOCKED, "snow", 14.0f, 8, 0 },
    { LEVEL_D_SNOWTRICK, "d_SnowTrick", "Snowboard Air Time", "dink_03", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_SPLIT_SCREEN | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK, "snow", 14.5f, 8, 0 },
    { LEVEL_D_VINE, "d_Vine", "Vine Climb", "dink_05", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK | LEVEL_NO_DAMAGE | LEVEL_SPLIT_SIDE_BY_SIDE, 0, 11.5f, 8, 0 },
    { LEVEL_D_DART, "d_dart", "Dart Tomb Dodgem", "dink_06", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK | LEVEL_NO_DAMAGE, 0, 12.0f, 8, 3 },
    { LEVEL_D_MUMMY, "d_Mummy", "Mummy Shuttle", "dink_07", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_ALWAYS_UNLOCKED | LEVEL_NO_DAMAGE, 0, 12.5f, 8, 3 },
    { LEVEL_D_HEAD, "d_Head", "Balloon Head Showdown", "dink_08", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK, 0, 12.5f, 8, 0 },
    { LEVEL_D_FRENZY, "d_Frenzy", "Feather Frenzy", "dink_09", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_ALWAYS_UNLOCKED | LEVEL_NO_DAMAGE, 0, 12.0f, 8, 0 },
    { LEVEL_D_SKEE, "d_Skee", "Chuckin\x92 Chickens", "dink_10", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_SPLIT_SCREEN | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME, 0, 9.0f, 8, 0 },
    { LEVEL_D_FROGGER, "d_Frogger", "Frog Derby", "dink_09", LEVEL_INTRO, 1, 1, 5,
      0x3 | LEVEL_SPLIT_SCREEN | LEVEL_ONE_OR_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_DAMAGE, 0, 11.5f, 8, 0 },
    { LEVEL_D_TENNIS, "d_Tennis", "Chicken Tennis", "dink_08", LEVEL_INTRO, 1, 1, 0,
      0x7 | LEVEL_TWO_PLAYERS | LEVEL_DINKY_GAME | LEVEL_NO_DAMAGE, 0, 12.0f, 8, 0 },
    { LEVEL_D_ARENA, "d_Arena", "Gloomleaf Arena", "dink_07", LEVEL_INTRO, 1, 1, 0, 0x3 | LEVEL_DINKY_GAME, 0, 12.0f, 8, 0 },
    { LEVEL_D_PULT, "d_Pult", "Catapult Chaos", "dink_06", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_TWO_PLAYERS | LEVEL_SPLIT_SCREEN | LEVEL_DINKY_GAME | LEVEL_TRACKS | LEVEL_NO_DAMAGE, 0, 12.0f, 8, 0 },
    { LEVEL_D_KUALIFIER, "D_Kualifier", "Barrel Blitz", "TAK2_04_rvr", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_DINKY_GAME | LEVEL_RIVER, 0, 14.0f, 8, 1 },
    { LEVEL_D_KRASHKOURSE, "D_KrashKourse", "Krash Kourse", "TAK2_04_rvr", LEVEL_INTRO, 1, 1, 0,
      0x3 | LEVEL_TWO_PLAYERS | LEVEL_SPLIT_SCREEN | LEVEL_DINKY_GAME | LEVEL_RIVER | LEVEL_NO_DAMAGE, 0, 11.0f, 8, 1 },
    { LEVEL_D_GLIDE, "d_Glide", "Glide Ride", "dink_05", LEVEL_INTRO, 1, 1, 2,
      0x3 | LEVEL_DINKY_GAME | LEVEL_NO_DAMAGE, 0, 12.5f, 8, 0 },
    { LEVEL_D_FLEA, "d_Flea", "Flea Flyer", "dink_04", LEVEL_INTRO, 1, 1, 0, 0x3 | LEVEL_DINKY_GAME, 0, 13.0f, 8, 1 },
    { LEVEL_D_TMPL, "d_Tmpl", "Dinky Games", "dink_01", LEVEL_INTRO, 1, 1, 0,
      0x7 | LEVEL_DINKY_GAME | LEVEL_NO_ATTACK, 0, 13.0f, 8, 0 },
    { LEVEL_HOLO, "HOLO", "Holodeck", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLONED, "HOLONED", "Animal test", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLODJR, "HOLODJR", "HOLODJR", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLOJIM, "HOLOJIM", "HOLOJIM", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLOBRAD, "HOLOBRAD", "HOLOBRAD", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLOJON, "HOLOJON", "HOLOJON", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLOPLAY, "HOLOPLAY", "Play Ground", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLOLAING, "HOLOLAING", "HOLOLAING", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HOLOCHRIS, "HOLOCHRIS", "HOLOCHRIS", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_INTRO, "Intro", "Main Menu World", "intro", LEVEL_TAK2_INTRO, 1, 0, 0, 0x1, 0, 7.0f, 8, 1 },
    { LEVEL_FOREST_ART, "FOREST_ART", "FOREST_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_SWAMP_ART, "SWAMP_ART", "SWAMP_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_ALPINE_ART, "ALPINE_ART", "ALPINE_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_PLANETARIUM_ART, "PLANETARIUM_ART", "PLANETARIUM_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_HIGHLANDSNOW_ART, "HIGHLANDSNOW_ART", "HIGHLANDSNOW_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_GEOTHERMAL_ART, "GEOTHERMAL_ART", "GEOTHERMAL_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_DREAMTEMPLE_ART, "DREAMTEMPLE_ART", "DREAMTEMPLE_ART", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_DREAM_ART, "DREAM_ART", "DREAM_ART", "", LEVEL_INTRO, 1, 1, 2, 0x1, 0, 2.0f, 8, 0 },
    { LEVEL_VILLAGERIFT_ART, "VILLAGERIFT_ART", "VILLAGERIFT_ART", "", LEVEL_INTRO, 1, 1, 0, 0, 0, 2.0f, 8, 0 },
    { LEVEL_MOONJUJUDREAM_ART, "MOONJUJUDREAM_ART", "MOONJUJUDREAM_ART", "", LEVEL_INTRO, 1, 1, 0, 0, 0, 6.0f, 8, 0 },
    { LEVEL_SHOWCASE, "SHOWCASE", "SHOWCASE", "", LEVEL_INTRO, 1, 1, 0, 0x1, 0, 6.0f, 8, 0 },
    { LEVEL_TAK2_INTRO, "Tak2_Intro", "Intro Cinematic", "", LEVEL_ST1N1, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_TAK_DEPART, "Tak_Depart", "Tak Departs Cinematic", "", LEVEL_ST1D1, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_TAK2_END, "Tak2_End", "Final Cinematic", "", LEVEL_TAK2GCCREDITS, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_TAK2GCCREDITS, "Tak2GCcredits", "CREDITS Cinematic", "", LEVEL_INTRO, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_WAKE, "Wake", "WAKE Cinematic", "", LEVEL_PLNTRM1A, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_GIANT, "Giant", "GIANT Cinematic", "", LEVEL_ST2RWA, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_PNRIFT2, "PNRift2", "PNRIFT2 Cinematic", "", LEVEL_ST2RAA, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_MNWHILE2, "MnWhile2", "MNWHILE2 Cinematic", "", LEVEL_ST2RWB, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
    { LEVEL_PNRIFT3, "PNRift3", "PNRIFT3 Cinematic", "", LEVEL_ST2RAB, 1, 1, 0, LEVEL_IS_MOVIE, 0, 2.0f, 8, 0 },
};

// By PlayerCharacter: the files of the models, the names, and a value that nothing reads.
const char* gPlayerModelNames[] = { "dave", "dave2", "jb", "lok", "jibolba", "flora", "fauna", "deadjuju", "tlaloc" };
}
static const char* sPlayerNames[] = { "Tak", "Tak", "JB", "Lok", "Jibolba", "Flora", "Fauna", "Dead Juju", "Tlaloc" };
static S32 sPlayerFlags[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1 };

extern "C" {
HeapPool kMainHeapPools[] = { { 288, 100 }, { 128, 1200 }, { 64, 300 }, { 32, 300 }, { 16, 2000 }, { 0, 0 } };
HeapPool kVirtualHeapPools[] = { { 0, 0 }, { 0, 0 } };
}

// Forgets the characters that the players chose.
extern "C" void CGameMgr__ResetCharacters(CGameMgr* self) {
    int none = 0;
    for (int i = 1; i >= 0; i--) self->characters[i] = none;
}

CGameMgr::CGameMgr() {
    DebugPrintf("sizeof( ts_Actor ) : %d\n", sizeof(ts_Actor));
    DebugPrintf("sizeof( CActor ) : %d\n", sizeof(CActor));
    DebugPrintf("sizeof( CProtagonist ) : %d\n", sizeof(CProtagonist));
    DebugPrintf("sizeof( CSimple ) : %d\n", sizeof(CSimple));
    DebugPrintf("sizeof( CFloater ) : %d\n", sizeof(CFloater));
    DebugPrintf("sizeof( CMover ) : %d\n", sizeof(CMover));
    DebugPrintf("sizeof( CFighter ) : %d\n", sizeof(CFighter));
    DebugPrintf("sizeof( CTriggerBox ) : %d\n", sizeof(CTriggerBox));
    DebugPrintf("sizeof( CVolTrigger ) : %d\n", sizeof(CVolTrigger));
    DebugPrintf("sizeof( CPickup ) : %d\n", sizeof(CPickup));
    DebugPrintf("sizeof( CPlant ) : %d\n", sizeof(CPlant));
    DebugPrintf("sizeof( CExploder ) : %d\n", sizeof(CExploder));
    currentState = 0;
    gGame = this;
    otherStart = -1;
    unk_0154 = 0;
    unlockExtras = 0;
    unlockDinkyGames = 0;
    unlockCharacters = 0;
    unk_0100 = 0;
    permanentDataLoaded = 0;
    pauseCheatFlag = 1;
    gMoviesInSubdirs = 1;
}

CGameMgr::~CGameMgr() {
    delete currentState;
}

// Start settings that differ from the defaults of the engine.
void CGameMgr::Configure(EngineConfig* config) {
    config->unk_00 = 1;
    config->unk_04 = 16;
    config->unk_18 = 16;
    config->unk_08 = 24;
    config->unk_0C = 1;
    config->unk_10 = 0;
    config->particles = 1900;
    config->emitters = 600;
    config->effectHandles = 1080;
    config->forces = 10;
    config->attachers = 350;
    config->swooshStreaks = 1800;
    config->swooshGenerators = 50;
    config->scenes = 3;
    config->sceneNodes = 2000;
    config->textures = 100;
    config->databaseObjects = 400;
    config->databaseRecords = 550;
    config->attacherInstances = 50;
    config->openFiles = 12;
    config->heapHandles = 18000;
    config->mainHeapPools = kMainHeapPools;
    config->virtualHeapPools = kVirtualHeapPools;
    config->heapSize = 0;
    strcpy(config->varDir, "var\\");
    strcpy(config->varFile, "Tak2.vap");
}
