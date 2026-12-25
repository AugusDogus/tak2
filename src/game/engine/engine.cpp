// The engine: construction, start-up with the settings of the game, the frame and the shutdown.
#define OWNS_801AADF0
#include "game/functions.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/variables.h"

struct EngineObject818 {
    S32 unk_00[2];
    // vtable pointer at 0x08

    virtual ~EngineObject818();
};

extern "C" {
extern char lbl_80378E18[];         // vtable of CEngine
extern char lbl_803791E8[];         // vtable of EngineBase
extern S32 lbl_804055B8;            // only cleared here
extern S32 lbl_804055BC;            // the controllers exist
void EngineConfig__SetDefaults(EngineConfig* config);
EngineBase* EngineBase_ctor(EngineBase* self) asm("EngineBase__ctor");
MemoryCard* MemoryCard__ctor(MemoryCard* self);
void EngineBase__Quit(EngineBase* self);
int fn_801AC490(CEngine* self);
int Platform__CreateControllers(CEngine* self);
int Platform__InitializeAudio(CEngine* self);
int fn_801AC51C(CEngine* self);

CEngine* CEngine__ctor(CEngine* self) {
    EngineBase_ctor(self);
    OFF(char*, self, 0x384) = lbl_80378E18;
    CInputMgr__ctor(&self->input);
    CSoundMgr__ctor((char*)&self->sound);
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
    OFF(char*, self, 0x384) = lbl_80378E18;
    if (self->startPath) delete[] self->startPath;
    delete self->console;
    self->sound.~CSoundMgr();
    self->input.CInputMgr::~CInputMgr();
    OFF(char*, self, 0x384) = lbl_803791E8;
    if (flags & 1) operator delete(self);
}
}

// Lets the game change the settings, passes them on and starts the runtime, the graphics and the game. 0 if one of them
// fails.
int CEngine::Init(const char* commandLine) {
    fn_801B76F4();
    if (commandLine && *commandLine) {
        startPath = new char[strlen(commandLine) + 1];
        strcpy(startPath, commandLine);
    }
    gGameStatic->Configure(&config);
    if (console) {
        consoleLink = new ConsoleLink(console);
        CmdCon__SetOutput((char*)(CConsole*)console, (int)(ConsoleLink*)consoleLink);
        fn_801AC51C(this);
        CmdCon__SetDirectory((char*)(CConsole*)console, config.varDir);
    }
    App__SetMaxOpenFiles(config.unk_20);
    App__SetHeapHandles(config.unk_24);
    App__SetHeapSize(config.unk_28);
    fn_801B88A4(config.unk_2C);
    fn_801B88B0(config.unk_30);
    if (!App__InitializeRuntime()) return 0;
    if (!fn_801AC490(this)) return 0;
    RenderSystem__SetParticleCount(config.unk_34);
    RenderSystem__SetEmitterCount(config.unk_38);
    RenderSystem__SetEffectHandleCount(config.unk_3C);
    RenderSystem__SetForceCount(config.unk_40);
    RenderSystem__SetAttacherCount(config.unk_44);
    RenderSystem__SetSwooshStreakCount(config.unk_48);
    RenderSystem__SetSwooshGeneratorCount(config.unk_4C);
    RenderSystem__SetSceneNodeCount(config.unk_54);
    RenderSystem__SetSceneCount(config.unk_50);
    RenderSystem__SetTextureCount(config.unk_58);
    RenderSystem__SetDatabaseObjectCount(config.unk_5C);
    RenderSystem__SetDatabaseRecordCount(config.unk_60);
    RenderSystem__SetChunkHandlerCount(config.unk_64);
    RenderSystem__SetMatrixCount(config.unk_68);
    RenderSystem__SetViewCount(config.unk_6C);
    RenderSystem__SetAttacherInstanceCount(config.unk_70);
    if (!RenderSystem__Initialize()) return 0;
    if (!gGameStatic->Init()) return 0;
    lbl_804055B8 = 0;
    fn_801B88C8();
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
    Audio__Shutdown((char*)&sound);
    CInputMgr__Shutdown((char*)&input);
    if (consoleLink) {
        CmdCon__SetOutput((char*)(CConsole*)console, 0);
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
    config->unk_38 = 250;
    config->unk_3C = 250;                   // effect handles
    config->unk_40 = 0;                     // for WindMgr__Initialize
    config->unk_44 = 0;
    config->unk_34 = 500;
    config->unk_48 = 100;
    config->unk_4C = 10;
    config->unk_5C = 100;
    config->unk_64 = 10;                    // for DBFileMgr__Initialize
    config->unk_70 = 0;
    config->SetCount(2, 200);
    config->unk_58 = 32;
    config->unk_60 = 250;
    config->unk_68 = 100;                   // for MatrixPool__Initialize
    config->unk_2C = 0;
    config->unk_6C = 16;
    config->unk_20 = 10;                    // open files
    config->unk_24 = 1000;                  // heap handles
    config->unk_30 = 0;
    config->unk_28 = 24 * 1024 * 1024;      // size of the main heap, which MemInit replaces
    strcpy(config->varDir, "var\\");
    strcpy(config->varFile, "game.vap");
}

// Called when the runtime has started. Nothing to do on the GameCube.
int fn_801AC490(CEngine* self) { return 1; }

int Platform__CreateControllers(CEngine* self) {
    if (!lbl_804055BC) {
        if (!CInputMgr__Init(&self->input)) return 0;
        lbl_804055BC = 1;
    }
    return 1;
}

int Platform__InitializeAudio(CEngine* self) {
    if (!Audio__InitializeDriver(&self->sound, 0)) return 0;
    return 1;
}

// Called when the console has its output. Nothing to do on the GameCube.
int fn_801AC51C(CEngine* self) { return 1; }

// Search order for FileStream__InitializePools.
int Platform__GetFileSearchOrder(CEngine* self) { return 1; }
}
