// CGameMgr, the application of the game: construction, destruction and the settings it gives to the engine.
#include "game/functions.h"
#include "game/actor.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"

extern "C" {
extern S32 gMoviesInSubdirs;                // movies lie in directories named by their first letter
extern char kMainHeapPools[];             // tables for EngineConfig
extern char kVirtualHeapPools[];
}

// The destructor below contains a copy of it.
inline GameApp::~GameApp() {}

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
    unk_0158 = -1;
    unk_0154 = 0;
    unlockExtras = 0;
    unlockDinkyGames = 0;
    unlockCharacters = 0;
    unk_0100 = 0;
    permanentDataLoaded = 0;
    unk_0104 = 1;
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
