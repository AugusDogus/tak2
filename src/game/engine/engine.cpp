// The engine: construction, start-up with the settings of the game, the frame and the shutdown.
#include "game/functions.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/variables.h"

extern "C" {
extern char CEngine__vtable[];         // vtable of CEngine
extern char EngineBase__vtable[];         // vtable of EngineBase
extern S32 lbl_804055B8;            // only cleared here
extern S32 gControllersCreated;            // the controllers exist

CEngine* CEngine__ctor(CEngine* self) {
    EngineBase__ctor(self);
    OFF(char*, self, 0x384) = CEngine__vtable;
    CInputMgr__ctor(&self->input);
    CSoundMgr__ctor(&self->sound);
    MemoryCard__ctor(&self->card);
    EngineConfig__SetDefaults(&self->config);
    self->startPath = 0;
    gInput = &self->input;
    gSound = &self->sound;
    gMemoryCard = &self->card;
    CConsole* console = new CConsole;
    self->console = console;
    gConsole = console;
    self->consoleLink = 0;
    self->unk_818 = 0;
    return self;
}

// Destructor of CEngine.
void CEngine__dtor(CEngine* self, int flags) {
    OFF(char*, self, 0x384) = CEngine__vtable;
    if (self->startPath) delete[] self->startPath;
    delete self->console;
    self->sound.~CSoundMgr();
    self->input.CInputMgr::~CInputMgr();
    OFF(char*, self, 0x384) = EngineBase__vtable;
    if (flags & 1) operator delete(self);
}
}

// Lets the game change the settings, passes them on and starts the runtime, the graphics and the game. 0 if one of them
// fails.
int CEngine::Init(const char* commandLine) {
    Platform__Startup();
    if (commandLine && *commandLine) {
        startPath = new char[strlen(commandLine) + 1];
        strcpy(startPath, commandLine);
    }
    gGameStatic->Configure(&config);
    if (console) {
        consoleLink = new ConsoleLink(console);
        CmdCon__SetOutput(console, consoleLink);
        Platform__OnConsoleReady(this);
        CmdCon__SetDirectory(console, config.varDir);
    }
    App__SetMaxOpenFiles(config.openFiles);
    App__SetHeapHandles(config.heapHandles);
    App__SetHeapSize(config.heapSize);
    App__SetMainHeapPools(config.mainHeapPools);
    App__SetVirtualHeapPools(config.virtualHeapPools);
    if (!App__InitializeRuntime()) return 0;
    if (!Platform__OnRuntimeStarted(this)) return 0;
    RenderSystem__SetParticleCount(config.particles);
    RenderSystem__SetEmitterCount(config.emitters);
    RenderSystem__SetEffectHandleCount(config.effectHandles);
    RenderSystem__SetForceCount(config.forces);
    RenderSystem__SetAttacherCount(config.attachers);
    RenderSystem__SetSwooshStreakCount(config.swooshStreaks);
    RenderSystem__SetSwooshGeneratorCount(config.swooshGenerators);
    RenderSystem__SetSceneNodeCount(config.sceneNodes);
    RenderSystem__SetSceneCount(config.scenes);
    RenderSystem__SetTextureCount(config.textures);
    RenderSystem__SetDatabaseObjectCount(config.databaseObjects);
    RenderSystem__SetDatabaseRecordCount(config.databaseRecords);
    RenderSystem__SetChunkHandlerCount(config.chunkHandlers);
    RenderSystem__SetMatrixCount(config.matrices);
    RenderSystem__SetViewCount(config.views);
    RenderSystem__SetAttacherInstanceCount(config.attacherInstances);
    if (!RenderSystem__Initialize()) return 0;
    if (!gGameStatic->Init()) return 0;
    lbl_804055B8 = 0;
    App__CheckMemoryHeaps();
    return 1;
}

extern "C" {
// Starts the controllers and the sound. A failure of the sound is ignored.
int Platform__InitializeDevices(CEngine* self) {
    if (!Platform__CreateControllers(self)) return 0;
    Platform__InitializeAudio(self);
    return 1;
}
}

void CEngine::Shutdown() {
    gGameStatic->Shutdown();
    Audio__Shutdown(&sound);
    CInputMgr__Shutdown(&input);
    if (consoleLink) {
        CmdCon__SetOutput(console, 0);
        delete consoleLink;
        consoleLink = 0;
    }
    if (unk_818) {
        delete unk_818;
        unk_818 = 0;
    }
    RenderSystem__Shutdown();
}

void CEngine::RunFrame() {
    input.BeginFrame();
    Audio__Update(&sound);
    if (!gGameStatic->Update()) EngineBase__Quit(this);
    PartitionMgr__Update(&gDataPath);
    input.EndFrame();
}

extern "C" {
// Default settings.
void EngineConfig__SetDefaults(EngineConfig* config) {
    memset(config, 0, sizeof(EngineConfig));
    config->unk_00 = 1;
    config->unk_1C = 0;
    config->unk_04 = 16;
    config->unk_08 = 16;
    config->unk_0C = 1;
    config->unk_10 = 0;
    config->unk_18 = 0;
    config->unk_14 = 1;
    config->emitters = 250;
    config->effectHandles = 250;
    config->forces = 0;
    config->attachers = 0;
    config->particles = 500;
    config->swooshStreaks = 100;
    config->swooshGenerators = 10;
    config->databaseObjects = 100;
    config->chunkHandlers = 10;
    config->attacherInstances = 0;
    config->SetSceneCounts(2, 200);
    config->textures = 32;
    config->databaseRecords = 250;
    config->matrices = 100;
    config->mainHeapPools = 0;
    config->views = 16;
    config->openFiles = 10;
    config->heapHandles = 1000;
    config->virtualHeapPools = 0;
    config->heapSize = 24 * 1024 * 1024;
    strcpy(config->varDir, "var\\");
    strcpy(config->varFile, "game.vap");
}

// Called when the runtime has started. Nothing to do on the GameCube.
int Platform__OnRuntimeStarted(CEngine* self) { return 1; }

int Platform__CreateControllers(CEngine* self) {
    if (!gControllersCreated) {
        if (!CInputMgr__Init(&self->input)) return 0;
        gControllersCreated = 1;
    }
    return 1;
}

int Platform__InitializeAudio(CEngine* self) {
    if (!Audio__InitializeDriver(&self->sound, 0)) return 0;
    return 1;
}

// Called when the console has its output. Nothing to do on the GameCube.
int Platform__OnConsoleReady(CEngine* self) { return 1; }

// Search order for FileStream__InitializePools.
int Platform__GetFileSearchOrder(CEngine* self) { return 1; }
}
