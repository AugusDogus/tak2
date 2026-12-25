// CGameMgr: start of the game, change between the title, the memory card check, the movies and a level, the data that stays
// loaded all the time, and the thread that shows disc errors while that data loads.
#define OWNS_80052EAC
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/model.h"
#include "game/save.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/text.h"
#include "game/world.h"

// Chunks of the script databases.
enum {
    kChunkAiScript = 0x25,          // .adb
    kChunkAnimScript = 0x26         // .sdb
};

struct DiscMessage {
    TextItem text;

    // Not the plain new and delete: the extra inline calls make the loop of DiscErrorThread__Main come out right.
    void* operator new(unsigned int size) { return Heap_New(size); }
    void operator delete(void* p) { Heap_Delete(p); }
};

extern "C" {
extern S32 lbl_80404ED4;                // the disc error thread has drawn a message
extern S32 lbl_80404EE4;                // either of these two skips the title screen
extern S32 lbl_80404EE8;
extern GP(char) lbl_80404F48;           // stack of the loading threads, 0x2000 bytes
extern ModelRef lbl_80405B78;           // result of CGameMgr__GetGuiseModel
extern char lbl_80391720[];             // built-in files: fonts\Karavan.dbl,
extern char lbl_803963C0[];             // fonts\Karavan.fnt,
extern char lbl_80397FE0[];             // and the banner and icon of the save file
extern char lbl_803C6B70[];             // OSThread of the disc error thread

int OSResumeThread(void* thread);
void OSCancelThread(void* thread);
void VISetBlack(int black);
void VIFlush();
void VIWaitForRetrace();
int DVDGetDriveStatus();

Font* DefaultFont() asm("DefaultFont__Get");
void SetGameTitle(const char* title) asm("File__SetGameName");
void SetClearColor(Color color) asm("Gfx__SetClearColor");
void* LoadDatabase(const char* name, int, int) asm("dblLoad");
int LoadModel(LoadContext* context, const char* name, const char* directory, int) asm("LoadModelDBL");
void LoadVoiceOverList(VoiceOverDB* db, const char* name) asm("VoiceOverDB__Load");
int PlayMovies(void* queue, char* (*errorText)(unsigned int)) asm("FmvQueue__Open");
// The caller sets no argument for the volume: it is still in f1 from Audio__GetMasterSfxVolume.
int SetDialogVolumeToSfx(void* sound) asm("Audio__SetMasterDialogVolume");

int CGameMgr__SetDisplayDefaults();
void CGameMgr__NewGame(CGameMgr* self);
void CGameMgr__LoadPermanentData(CGameMgr* self);
void* CGameMgr__LoadPersistentDatabase(CGameMgr* self, const char* name);
void CGameMgr__RegisterBuiltInFile(CGameMgr* self, const char* name, void* data, int size);
void CGameMgr__LoadPersistentAnimations(CGameMgr* self, const char* name);
void CGameMgr__LoadPersistentAnimScript(CGameMgr* self, const char* name);
int CGameMgr__LoadPersistentAiScript(CGameMgr* self, const char* name);
int fn_80053D10(CGameMgr* self);
void DiscErrorThread__Start(char* stack, unsigned int size);
void DiscErrorThread__Stop();
void* DiscErrorThread__Main(void*);
int CGameMgr__LoadAvatarData(CGameMgr* self);
void CPersistentData__SetInt(PersistentData* self, const char* name, int value);
int CPersistentData__AddInt(PersistentData* self, const char* name, int n);
}

static inline int GetDiscError() { return DVD__MapStatusToFileError(DVDGetDriveStatus(), 0); }
static inline void DrawFrame() { Render__DrawFrame(); }
static inline void DrawMenus()
{
    MenuItem__DrawQueued();
    DrawFrame();
}

static inline void ClearUnk24(GameSetup* setup) { setup->unk_24 = 0; }
static inline void ShowTitle(GameSetup* setup) { setup->state = SETUP_TITLE; }

static inline void ApplyVolume(GameSetup* setup)
{
    Audio__SetMasterSfxVolume(gSound, setup->sfxVolume);
    Audio__SetMasterMusicVolume(gSound, setup->musicVolume);
    Audio__SetMasterDialogVolume(gSound, setup->sfxVolume);
}

// Draws the first frame of the title from the built-in font, loads what stays in memory, and starts the title.
int CGameMgr::Init()
{
    int zero = 0;
    startPhase = zero;
    unk_54AC = zero;
    unk_54B0 = zero;
    guiseData = (void*)zero;
    guise = -1;
    if (!CGameMgr__SetDisplayDefaults()) return 0;
    CEngine* engine = gEngine;
    unk_010C = zero;
    CompressedBlock__Register(lbl_80391720, "fonts\\Karavan.dbl");
    unsigned int titleShown = 0;        // time in milliseconds
    CGameMgr__RegisterBuiltInFile(this, "fonts\\Karavan.fnt", lbl_803963C0, sizeof(FontFile));
    Database__FinalizeRegistration();
    CGameMgr__RegisterBuiltInFile(this, "jjgcn.ico", lbl_80397FE0, 0x1460);
    DefaultFont__Load("fonts\\karavan");
    Database__SetPersistent(DefaultFont()->textures, 1);
    Database__FinalizeRegistration();
    gGfxContext->keepMaterials = 1;
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        fn_802BEF44();
        fn_801B88C8();
        int black = titleShown;
        Gfx__SetClearColor(&black);
        Gfx__SetClearColorEnabled(1);
        for (int i = 0; i <= 3; i++) {
            Render__DrawFrame();
            unsigned int start = Timer__GetMilliseconds();
            while (Timer__GetMilliseconds() - start < 50) {}
        }
        gRequestedLevel[0] = -1;
        currentState = new TitleState(this, &setup);
        currentState->Init();
        currentState->Update();
        Render__DrawFrame();
        fn_801B88C8();
        gGfxContext->keepMaterials = 0;
        titleShown = Timer__GetMilliseconds();
        delete currentState;
        currentState = 0;
        DefaultFont__Release();
        RenderSystem__Reset();
    }
    CSoundMgr* sound = gSound;
    strcpy(sound->path, "english\\");
    StreamQueue__AppendPath(&sound->dialog, sound->path);
    Platform__InitializeDevices(engine);
    Script__RegisterCommonNatives();
    fn_80099628();
    Script__RegisterGameNatives();
    dinkyTemple = new DinkyTemple;
    CGameMgr__ResetCharacters((char*)this);
    saveGame = (SaveGame*)SaveGame__ctor((char*)Heap_New(sizeof(SaveGame)));
    cutscenePlayer = new CutscenePlayer;
    nextIdleMovie = 0;
    DiscErrorThread__Start(lbl_80404F48, 0x2000);
    unsigned int start = Timer__GetMilliseconds();
    while (Timer__GetMilliseconds() - start < 1250) {}
    CGameMgr__LoadPermanentData(this);
    DiscErrorThread__Stop();
    LoadingScreen__StartThread(&loadingScreen);
    unk_00E0 = 1;
    unk_00EC = 0;
    twoPlayers = zero;
    gMemoryCard->Initialize("jjgcn.ico", "Bigjuj0_2003.hdr", 1);
    SetGameTitle("Tak 2: The Staff of Dreams");
    Audio__SetMasterSfxVolume(gSound, 0.7f);
    Audio__SetMasterMusicVolume(gSound, 0.7f);
    CSoundMgr* volumes = gSound;
    Audio__GetMasterSfxVolume(volumes);
    SetDialogVolumeToSfx(volumes);
    // The characters of the mini games that are unlocked from the start.
    CPersistentData__AddInt(&persistentData, "dinkyChar_jibolba", 1);
    CPersistentData__AddInt(&persistentData, "dinkyChar_dave2", 1);
    CPersistentData__AddInt(&persistentData, "dinkyChar_flora", 1);
    for (unsigned int i = 0; i < gInput->GetNumDevices(); i++) gInput->GetDevice(i)->rumbleOn = 1;
    GameSetup* s = &setup;
    s->sfxVolume = Audio__GetMasterSfxVolume(gSound);
    s->musicVolume = Audio__GetMasterMusicVolume(gSound);
    s->stereo = 1;
    for (unsigned int i = 0; i < 2; i++) setup.rumble[i] = 1;
    if (unk_0158 != -1) return fn_80053D10(this);
    CGameMgr__NewGame(this);
    currentState = new TitleState(this, &setup);
    if (!GameApp__SetCurrentLoop(this, currentState)) return 0;
    if (titleShown) ((TitleState*)(AppState*)currentState)->timeLeft -= (float)(Timer__GetMilliseconds() - titleShown) * 0.001f;
    return 1;
}

int CGameMgr::Shutdown()
{
    CompressedBlock__UnregisterAll();
    CutscenePlayer__Unload((char*)(CutscenePlayer*)cutscenePlayer, 1);
    File__DestroyAll(1);
    return 1;
}

// Replaces the current state. A level that is a movie is played here, until a real level follows.
void CGameMgr::SetMode(int mode)
{
    if (currentState) delete currentState;
    currentState = 0;
    RenderSystem__Reset();
    switch (mode) {
    case kTitle:
        currentState = new TitleState(this, &setup);
        break;
    case kCardCheck:
        currentState = new CardCheckState(this, &setup);
        break;
    case kIntroMovies: {
        void* movies = FmvQueue__Construct(Heap_New(sizeof(FmvQueue)));
        S32 done = 0;
        FmvQueue__AddMovie(movies, "thq", 1);
        FmvQueue__AddMovie(movies, "nick", 1);
        FmvQueue__AddMovie(movies, "avlogo", 1);
        FmvQueue__AddMovie(movies, "BinkLogo", 1);
        DefaultFont__Load("fonts\\karavan");
        PlayMovies(movies, GetDiscErrorText);
        while (!done && FmvQueue__PlayNext(movies, &done)) {}
        FmvQueue__Close(movies);
        if (movies) FmvQueue__Destroy(movies, 3);
        DefaultFont__Release();
        currentState = new CWorld(this, &setup);
        ClearUnk24(&setup);
        break;
    }
    case kLevel: {
        currentState = new CWorld(this, &setup);
        if (lbl_803C64B4.level == LEVEL_INTRO && setup.state == SETUP_MAIN_MENU) {
            lbl_803C64B4.level = LEVEL_TAK2_INTRO;
            CWorld__NewGame(currentState, 0);
        }
        while (gLevels[lbl_803C64B4.level].flags & LEVEL_IS_MOVIE) {
            DefaultFont__Load("fonts\\karavan");
            void* movies = FmvQueue__Construct(Heap_New(sizeof(FmvQueue)));
            S32 done = 0;
            ApplyVolume(&setup);
            if (lbl_803C64B4.level == LEVEL_TAK2_INTRO) FmvQueue__AddMovie(movies, gLevels[lbl_803C64B4.level].name, 1);
            else FmvQueue__AddMovie(movies, gLevels[lbl_803C64B4.level].name, 0);
            CPersistentData__SetInt(&gGame->persistentData, gLevels[lbl_803C64B4.level].name, 1);
            PlayMovies(movies, GetDiscErrorText);
            while (!done && FmvQueue__PlayNext(movies, &done)) {}
            FmvQueue__Close(movies);
            if (movies) FmvQueue__Destroy(movies, 3);
            DefaultFont__Release();
            lbl_803C64B4.level = gLevels[lbl_803C64B4.level].next;
            if (lbl_803C64B4.level == LEVEL_INTRO) ShowTitle(&setup);
        }
        break;
    }
    }
    if (currentState) nextState = currentState;
}

extern "C" {
// Sets the default clip distances, fog and clear colour.
int CGameMgr__SetDisplayDefaults()
{
    float nearZ = 0.05f;
    float farZ = 500.0f;
    Color color = { 0x94, 0xB0, 0xB4, 0 };
    Gfx__SetNearZ(nearZ);
    Gfx__SetFarZ(farZ);
    SetClearColor(color);
    Gfx__SetFogEnabled(1);             // fog on
    Gfx__SetFogStart(farZ * 0.4f);   // from here
    Gfx__SetFogEnd(farZ);          // to here
    Gfx__SetFogMode(0);             // mode
    Gfx__SetFogDensity(0.8f);          // density
    Gfx__SetFogColor(color);
    return 1;
}

// Resets the settings for a new game with one player.
void CGameMgr__NewGame(CGameMgr* self)
{
    lbl_803C64B4.previous = lbl_803C64B4.level;
    CGameMgr* game = gGame;
    lbl_803C64B4.characters[0] = self->setup.characters[0] = game->characters[0];
    lbl_803C64B4.characters[1] = self->setup.characters[1] = game->characters[1];
    self->setup.numPlayers = 1;
    self->setup.unk_00 = 0;
    self->setup.unk_24 = 0;
    self->setup.numExtraActors = 0;
    CPersistentData__SetInt(&self->persistentData, "phase", self->startPhase);
}

// Id of a level by its directory or movie name, -1 if there is none.
int CGameMgr__FindLevel(CGameMgr*, const char* name)
{
    for (int i = 0; i <= LEVEL_PNRIFT3; i++)
        if (!strcasecmp(gLevels[i].name, name)) return gLevels[i].id;
    return -1;
}

// Loads the data that stays in memory for the whole game.
void CGameMgr__LoadPermanentData(CGameMgr* self)
{
    int one = 1;
    gGfxContext->keepMaterials = one;
    void* preload = LoadingScreen__LoadLevelArchive(&self->loadingScreen, "preload");
    if (preload) Database__SetPersistent(preload, 1);
    LoadContext__SetBasePath(&gDataPath, "");
    Sfx__Init2D("m\\menu", 4);
    CGameMgr__LoadPersistentDatabase(self, "MiscObj\\BoneInfo.dbl");
    LoadContext__Clear(&gDataPath);
    LoadContext__SetBasePath(&gDataPath, "\0");     // not the "" above: the game has a second empty text here
    CGameMgr__LoadPersistentDatabase(self, "shell\\gadgets.dbl");
    CGameMgr__LoadPersistentDatabase(self, "Shell\\shell.dbl");
    CGameMgr__LoadPersistentDatabase(self, "fluff\\Loading.dbl");
    CGameMgr__LoadPersistentDatabase(self, "fluff\\inventoryicons_gcn.dbl");
    CGameMgr__LoadPersistentDatabase(self, "Flares\\flares.dbl");
    LoadModel(&gDataPath, "RFoot", "MiscObj\\", 1);
    LoadModel(&gDataPath, "LFoot", "MiscObj\\", 1);
    LoadModel(&gDataPath, "Shadow", "MiscObj\\", 1);
    LoadModel(&gDataPath, "SqarShad", "MiscObj\\", 1);
    LoadModel(&gDataPath, "SpawnFeather", 0, 1);
    LoadModel(&gDataPath, "BlueFeather", 0, 1);
    LoadModel(&gDataPath, "PurpleFeather", 0, 1);
    LoadModel(&gDataPath, "YellowFeather", 0, 1);
    LoadModel(&gDataPath, "Cube", 0, 1);
    LoadModel(&gDataPath, "tiki", 0, 1);
    LoadModel(&gDataPath, "dreammana", 0, 1);
    LoadModel(&gDataPath, "acorn", "Weapons\\", 1);
    LoadModel(&gDataPath, "null", "Weapons\\", 1);
    LoadModel(&gDataPath, "dart", "Weapons\\", 1);
    LoadModel(&gDataPath, "bolas", "Weapons\\", 1);
    LoadModel(&gDataPath, "catapultstone", "Weapons\\", 1);
    LoadModel(&gDataPath, "pirahna", "Weapons\\", 1);
    CGameMgr__LoadPersistentAiScript(self, "environ\\stink\\stink.adb");
    CGameMgr__LoadPersistentAiScript(self, "environ\\bees\\bees.adb");
    CGameMgr__LoadAvatarData(self);
    CGameMgr__LoadPersistentDatabase(self, "particles\\Tak2Particles.dbl");
    fn_802BEF44();
    Database__FinalizeRegistration();
    gGfxContext->keepMaterials = 0;
    LoadVoiceOverList(&gVoiceOver, "VoiceOvr/VoiceOverDB.tup");
    self->unk_0150 = one;
}

// Loads a database that stays in memory.
void* CGameMgr__LoadPersistentDatabase(CGameMgr*, const char* name)
{
    void* database = LoadDatabase(name, 0, 0);
    Database__SetPersistent(database, 1);
    return database;
}

// Registers a built-in file that is kept, so that opening `name` reads the data in memory.
void CGameMgr__RegisterBuiltInFile(CGameMgr*, const char* name, void* data, int size)
{
    File* file = (File*)File__OpenRegistered(name, data, size);
    if (file) file->persistent = 1;
}

// Loads a database with animations that stays in memory.
void CGameMgr__LoadPersistentAnimations(CGameMgr*, const char* name)
{
    Database__SetPersistent(LoadDatabase(name, 0, 0), 1);
    AnimationTable__Load(name, 0, 0);
}

// Loads and registers an animation script that stays in memory. The actor is not used: the last argument is 0.
void CGameMgr__LoadPersistentAnimScript(CGameMgr*, const char* name)
{
    Database__SetPersistent(LoadDatabase(name, 0, 0), 1);
    char actor[sizeof(ts_Actor)];
    AnimScript__LoadThread(actor, TS_THREAD_ANIM, name, kChunkAnimScript, 0);
}

// The same for the AI script of an object.
int CGameMgr__LoadPersistentAiScript(CGameMgr*, const char* name)
{
    Database__SetPersistent(LoadDatabase(name, 0, 0), 1);
    char actor[sizeof(ts_Actor)];
    AnimScript__LoadThread(actor, TS_THREAD_AI, name, kChunkAiScript, 0);
}

int fn_80053D10(CGameMgr*) { return 1; }

// Starts the disc error thread on the given stack.
void DiscErrorThread__Start(char* stack, unsigned int size)
{
    DefaultFont__Load("fonts\\karavan");
    OSCreateThread(lbl_803C6B70, (void*)DiscErrorThread__Main, 0, stack + size, size, 3, 1);
    OSResumeThread(lbl_803C6B70);
}

// Stops the disc error thread. If it has drawn a message, the screen is black for two frames.
void DiscErrorThread__Stop()
{
    OSCancelThread(lbl_803C6B70);
    if (lbl_80404ED4) {
        VISetBlack(1);
        VIFlush();
        gfxFifoHangCheck(0);
        gfxFifoHangCheck(0);
        VISetBlack(0);
        VIFlush();
    }
}

// The disc error thread: draws the message in every frame while the drive reports a problem.
void* DiscErrorThread__Main(void*)
{
    int lastError = 0;
    for (;;) {
        VIWaitForRetrace();
        int error = GetDiscError();
        if (error) {
            lbl_80404ED4 = 1;
            DiscMessage* message = new DiscMessage;
            message->text.SetPivot(0.5f, 0.5f);
            message->text.SetScreenPos(0.5f, 0.5f);
            message->text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            message->text.SetText(GetDiscErrorText(error));
            message->text.SetWrapWidth(512.0f);
            message->text.Draw();
            DrawMenus();
            delete message;
        } else if (lastError) {
            DrawFrame();
        }
        lastError = error;
    }
}

void fn_80053EC8(CGameMgr*) {}

// Loads the animations and scripts of the avatar.
int CGameMgr__LoadAvatarData(CGameMgr* self)
{
    CGameMgr__LoadPersistentAnimations(self, "players\\dave\\dave.mdb");
    CGameMgr__LoadPersistentAnimScript(self, "players\\dave\\dave.sdb");
    CGameMgr__LoadPersistentAnimScript(self, "players\\dave\\dave2.sdb");
    SceneMgr__ReserveBuckets(1, 1, 1, 1, 1);
}

// Model of the guise the avatar wears.
ModelRef* CGameMgr__GetGuiseModel(CGameMgr* self)
{
    Database__ResolveRootObject(&lbl_80405B78, (int)(void*)self->guiseData, 0);
    return &lbl_80405B78;
}
}
