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
void fn_801AC37C(EngineConfig* config);
EngineBase* EngineBase_ctor(EngineBase* self) asm("fn_801AC8A0");
MemoryCard* CGfxMgr_ctor(MemoryCard* self);
void fn_801AC8F4(EngineBase* self);
int fn_801AC490(CEngine* self);
int Platform__CreateControllers(CEngine* self);
int fn_801AC4E4(CEngine* self);
int fn_801AC51C(CEngine* self);

CEngine* CEngine_ctor(CEngine* self) {
    EngineBase_ctor(self);
    OFF(char*, self, 0x384) = lbl_80378E18;
    fn_801AE734(&self->input);
    CSoundMgr_ctor((char*)&self->sound);
    CGfxMgr_ctor(&self->card);
    fn_801AC37C(&self->config);
    self->startPath = 0;
    gInput = &self->input;
    gSound = &self->sound;
    gGfx = &self->card;
    CConsole* console = new CConsole;
    self->console = console;
    gConsole = console;
    self->consoleLink = 0;
    self->unk_818 = 0;
    return self;
}

// Destructor of CEngine.
void fn_801ABF7C(CEngine* self, int flags) {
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
        fn_801C1A40((char*)(CConsole*)console, (int)(ConsoleLink*)consoleLink);
        fn_801AC51C(this);
        fn_801C20F8((char*)(CConsole*)console, config.varDir);
    }
    fn_801B88BC(config.unk_20);
    fn_801B8898(config.unk_24);
    fn_801B888C(config.unk_28);
    fn_801B88A4(config.unk_2C);
    fn_801B88B0(config.unk_30);
    if (!App__InitializeRuntime()) return 0;
    if (!fn_801AC490(this)) return 0;
    fn_80272494(config.unk_34);
    fn_802724A0(config.unk_38);
    fn_80272488(config.unk_3C);
    fn_802724AC(config.unk_40);
    fn_802724B8(config.unk_44);
    fn_802724C4(config.unk_48);
    fn_802724D0(config.unk_4C);
    fn_8027247C(config.unk_54);
    fn_80272470(config.unk_50);
    fn_802724F4(config.unk_58);
    fn_802724DC(config.unk_5C);
    fn_802724E8(config.unk_60);
    fn_80272524(config.unk_64);
    fn_80272500(config.unk_68);
    fn_8027250C(config.unk_6C);
    fn_80272518(config.unk_70);
    if (!fn_80272128()) return 0;
    if (!gGameStatic->Init()) return 0;
    lbl_804055B8 = 0;
    fn_801B88C8();
    return 1;
}

extern "C" {
// Starts the controllers and the sound. A failure of the sound is ignored.
int fn_801AC1EC(CEngine* self) {
    if (!Platform__CreateControllers(self)) return 0;
    fn_801AC4E4(self);
    return 1;
}
}

void CEngine::Shutdown() {
    gGameStatic->Shutdown();
    Audio__Shutdown((char*)&sound);
    fn_801AE860((char*)&input);
    if (consoleLink) {
        fn_801C1A40((char*)(CConsole*)console, 0);
        delete consoleLink;
        consoleLink = 0;
    }
    if (unk_818) {
        delete unk_818;
        unk_818 = 0;
    }
    fn_802723C0();
}

void CEngine::RunFrame() {
    input.BeginFrame();
    fn_8025D5A0(&sound);
    if (!gGameStatic->Update()) fn_801AC8F4(this);
    PartitionMgr__Update(&gDataPath);
    input.EndFrame();
}

extern "C" {
// Default settings.
void fn_801AC37C(EngineConfig* config) {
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
        if (!CInputMgr_Init(&self->input)) return 0;
        lbl_804055BC = 1;
    }
    return 1;
}

int fn_801AC4E4(CEngine* self) {
    if (!Audio__InitializeDriver(&self->sound, 0)) return 0;
    return 1;
}

// Called when the console has its output. Nothing to do on the GameCube.
int fn_801AC51C(CEngine* self) { return 1; }

// Search order for FileStream__InitializePools.
int fn_801AC524(CEngine* self) { return 1; }
}
