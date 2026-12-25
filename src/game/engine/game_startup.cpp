// CGameMgr: start of the game, change between the title, the memory card check, the movies and a level, the data that stays
// loaded all the time, and the thread that shows disc errors while that data loads.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/inline/clock.h"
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
#include "game/data/built_in_files.h"

struct DiscMessage {
    TextItem text;

    // Not the plain new and delete: the extra inline calls make the loop of DiscErrorThread__Main come out right.
    void* operator new(unsigned int size) { return Heap_New(size); }
    void operator delete(void* p) { Heap_Delete(p); }
};

extern "C" {
S32 gDiscErrorThread[0x318 / 4];           // OSThread of the disc error thread
CGameMgr gGameMgrStatic;
S32 gDiscErrorShown = 0;                   // the disc error thread has drawn a message
GameApp* gGameStatic = &gGameMgrStatic;
CGameMgr* gGame = 0;
S32 gGameAppValue = 1;                      // value of CGameMgr::SetAppValue
S32 gSkipTitleOnce = 0;                    // either of these two skips the title screen
S32 gSkipTitle = 0;
}
static S32 sUnusedLevel = -1;              // no code uses it

extern "C" {
extern GP(char) gLoadingThreadStack;           // stack of the loading threads, 0x2000 bytes

int OSResumeThread(void* thread);
void OSCancelThread(void* thread);
}

static inline int GetDiscError() { return DVD__MapStatusToFileError(DVDGetDriveStatus(), 0); }
static inline void DrawFrame() { Render__DrawFrame(); }
static inline void DrawMenus()
{
    MenuItem__DrawQueued();
    DrawFrame();
}

static inline void ClearCardState(GameSetup* setup) { setup->cardState = 0; }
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
    CompressedBlock__Register((CompressedBlock*)&kKaravanDatabase, "fonts\\Karavan.dbl");
    unsigned int titleShown = 0;        // time in milliseconds
    CGameMgr__RegisterBuiltInFile(this, "fonts\\Karavan.fnt", (char*)&kKaravanFont, sizeof(kKaravanFont));
    Database__FinalizeRegistration();
    CGameMgr__RegisterBuiltInFile(this, "jjgcn.ico", (char*)&kSaveIcon, sizeof(kSaveIcon));
    DefaultFont__Load("fonts\\karavan");
    Database__SetPersistent((DatabaseFile*)DefaultFont__Get()->textures, 1);
    Database__FinalizeRegistration();
    gGfxContext->keepMaterials = 1;
    if (!gSkipTitleOnce && !gSkipTitle) {
        TexBind__OnDataLoaded();
        App__CheckMemoryHeaps();
        int black = titleShown;
        Gfx__SetClearColor(*(Color*)&black);
        Gfx__SetClearColorEnabled(1);
        for (int i = 0; i <= 3; i++) {
            Render__DrawFrame();
            unsigned int start = Timer__GetMilliseconds();
            while (Timer__GetMilliseconds() - start < 50) {}
        }
        gLevelRequest.level = -1;
        currentState = new TitleState(this, &setup);
        currentState->Init();
        currentState->Update();
        Render__DrawFrame();
        App__CheckMemoryHeaps();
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
    LevelScript__InitSystem();
    Script__RegisterGameNatives();
    dinkyTemple = new DinkyTemple;
    CGameMgr__ResetCharacters(this);
    saveGame = SaveGame__ctor((SaveGame*)Heap_New(sizeof(SaveGame)));
    cutscenePlayer = new CutscenePlayer;
    nextIdleMovie = 0;
    DiscErrorThread__Start(gLoadingThreadStack, 0x2000);
    unsigned int start = Timer__GetMilliseconds();
    while (Timer__GetMilliseconds() - start < 1250) {}
    CGameMgr__LoadPermanentData(this);
    DiscErrorThread__Stop();
    LoadingScreen__StartThread(&loadingScreen);
    cardUsable = 1;
    optionsFromMainMenu = 0;
    twoPlayers = zero;
    gMemoryCard->Initialize("jjgcn.ico", "Bigjuj0_2003.hdr", 1);
    File__SetGameName("Tak 2: The Staff of Dreams");
    Audio__SetMasterSfxVolume(gSound, 0.7f);
    Audio__SetMasterMusicVolume(gSound, 0.7f);
    CSoundMgr* volumes = gSound;
    Audio__SetMasterDialogVolume(volumes, Audio__GetMasterSfxVolume(volumes));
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
    if (unk_0158 != -1) return CGameMgr__StartOtherwise(this);
    CGameMgr__NewGame(this);
    currentState = new TitleState(this, &setup);
    if (!GameApp__SetCurrentLoop(this, currentState)) return 0;
    if (titleShown) ((TitleState*)currentState)->timeLeft -= (float)(Timer__GetMilliseconds() - titleShown) * 0.001f;
    return 1;
}

int CGameMgr::Shutdown()
{
    CompressedBlock__UnregisterAll();
    CutscenePlayer__Unload(cutscenePlayer, 1);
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
        FmvQueue* movies = FmvQueue__Construct((FmvQueue*)Heap_New(sizeof(FmvQueue)));
        S32 done = 0;
        FmvQueue__AddMovie(movies, "thq", 1);
        FmvQueue__AddMovie(movies, "nick", 1);
        FmvQueue__AddMovie(movies, "avlogo", 1);
        FmvQueue__AddMovie(movies, "BinkLogo", 1);
        DefaultFont__Load("fonts\\karavan");
        FmvQueue__Open(movies, GetDiscErrorText);
        while (!done && FmvQueue__PlayNext(movies, &done)) {}
        FmvQueue__Close(movies);
        if (movies) FmvQueue__Destroy(movies, 3);
        DefaultFont__Release();
        currentState = new CWorld(this, &setup);
        ClearCardState(&setup);
        break;
    }
    case kLevel: {
        currentState = new CWorld(this, &setup);
        if (gLevelRequest.level == LEVEL_INTRO && setup.state == SETUP_MAIN_MENU) {
            gLevelRequest.level = LEVEL_TAK2_INTRO;
            CWorld__NewGame((CWorld*)(AppState*)currentState, 0);
        }
        while (gLevels[gLevelRequest.level].flags & LEVEL_IS_MOVIE) {
            DefaultFont__Load("fonts\\karavan");
            FmvQueue* movies = FmvQueue__Construct((FmvQueue*)Heap_New(sizeof(FmvQueue)));
            S32 done = 0;
            ApplyVolume(&setup);
            if (gLevelRequest.level == LEVEL_TAK2_INTRO) FmvQueue__AddMovie(movies, gLevels[gLevelRequest.level].name, 1);
            else FmvQueue__AddMovie(movies, gLevels[gLevelRequest.level].name, 0);
            CPersistentData__SetInt(&gGame->persistentData, gLevels[gLevelRequest.level].name, 1);
            FmvQueue__Open(movies, GetDiscErrorText);
            while (!done && FmvQueue__PlayNext(movies, &done)) {}
            FmvQueue__Close(movies);
            if (movies) FmvQueue__Destroy(movies, 3);
            DefaultFont__Release();
            gLevelRequest.level = gLevels[gLevelRequest.level].next;
            if (gLevelRequest.level == LEVEL_INTRO) ShowTitle(&setup);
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
    Gfx__SetClearColor(color);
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
    gLevelRequest.previous = gLevelRequest.level;
    CGameMgr* game = gGame;
    gLevelRequest.characters[0] = self->setup.characters[0] = game->characters[0];
    gLevelRequest.characters[1] = self->setup.characters[1] = game->characters[1];
    self->setup.numPlayers = 1;
    self->setup.unk_00 = 0;
    self->setup.cardState = 0;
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

char* strtok(char* text, const char* separators);

// Dropped by the linker of the original, which kept the separators. The rest is a guess: takes the first word that names a level.
void CGameMgr__Dropped1(CGameMgr* self, char* line)
{
    for (char* word = strtok(line, " ,\t\n\"'"); word; word = strtok(0, " ,\t\n\"'")) {
        int level = CGameMgr__FindLevel(self, word);
        if (level != -1) {
            gLevelRequest.level = level;
            return;
        }
    }
}

// Loads the data that stays in memory for the whole game.
void CGameMgr__LoadPermanentData(CGameMgr* self)
{
    int one = 1;
    gGfxContext->keepMaterials = one;
    void* preload = LoadingScreen__LoadLevelArchive(&self->loadingScreen, "preload");
    if (preload) Database__SetPersistent((DatabaseFile*)preload, 1);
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
    LoadModelDBL(&gDataPath, "RFoot", "MiscObj\\", 1);
    LoadModelDBL(&gDataPath, "LFoot", "MiscObj\\", 1);
    LoadModelDBL(&gDataPath, "Shadow", "MiscObj\\", 1);
    LoadModelDBL(&gDataPath, "SqarShad", "MiscObj\\", 1);
    LoadModelDBL(&gDataPath, "SpawnFeather", 0, 1);
    LoadModelDBL(&gDataPath, "BlueFeather", 0, 1);
    LoadModelDBL(&gDataPath, "PurpleFeather", 0, 1);
    LoadModelDBL(&gDataPath, "YellowFeather", 0, 1);
    LoadModelDBL(&gDataPath, "Cube", 0, 1);
    LoadModelDBL(&gDataPath, "tiki", 0, 1);
    LoadModelDBL(&gDataPath, "dreammana", 0, 1);
    LoadModelDBL(&gDataPath, "acorn", "Weapons\\", 1);
    LoadModelDBL(&gDataPath, "null", "Weapons\\", 1);
    LoadModelDBL(&gDataPath, "dart", "Weapons\\", 1);
    LoadModelDBL(&gDataPath, "bolas", "Weapons\\", 1);
    LoadModelDBL(&gDataPath, "catapultstone", "Weapons\\", 1);
    LoadModelDBL(&gDataPath, "pirahna", "Weapons\\", 1);
    CGameMgr__LoadPersistentAiScript(self, "environ\\stink\\stink.adb");
    CGameMgr__LoadPersistentAiScript(self, "environ\\bees\\bees.adb");
    CGameMgr__LoadAvatarData(self);
    CGameMgr__LoadPersistentDatabase(self, "particles\\Tak2Particles.dbl");
    TexBind__OnDataLoaded();
    Database__FinalizeRegistration();
    gGfxContext->keepMaterials = 0;
    VoiceOverDB__Load(&gVoiceOver, "VoiceOvr/VoiceOverDB.tup");
    self->permanentDataLoaded = one;
}

// Loads a database that stays in memory.
DatabaseFile* CGameMgr__LoadPersistentDatabase(CGameMgr*, const char* name)
{
    DatabaseFile* database = dblLoad(name, 0, 0);
    Database__SetPersistent(database, 1);
    return database;
}

// Registers a built-in file that is kept, so that opening `name` reads the data in memory.
void CGameMgr__RegisterBuiltInFile(CGameMgr*, const char* name, char* data, int size)
{
    File* file = File__OpenRegistered(name, data, size);
    if (file) file->persistent = 1;
}

// Loads a database with animations that stays in memory.
void CGameMgr__LoadPersistentAnimations(CGameMgr*, const char* name)
{
    Database__SetPersistent(dblLoad(name, 0, 0), 1);
    AnimationTable__Load(name, 0, 0);
}

// Loads and registers an animation script that stays in memory. The actor is not used: the last argument is 0.
void CGameMgr__LoadPersistentAnimScript(CGameMgr*, const char* name)
{
    Database__SetPersistent(dblLoad(name, 0, 0), 1);
    char actor[sizeof(ts_Actor)];
    AnimScript__LoadThread((ts_Actor*)actor, TS_THREAD_ANIM, name, kChunkAnimScript, 0);
}

// The same for the AI script of an object.
int CGameMgr__LoadPersistentAiScript(CGameMgr*, const char* name)
{
    Database__SetPersistent(dblLoad(name, 0, 0), 1);
    char actor[sizeof(ts_Actor)];
    AnimScript__LoadThread((ts_Actor*)actor, TS_THREAD_AI, name, kChunkAiScript, 0);
}

// Init returns the result of this if member 0x158 is not -1, which never happens.
int CGameMgr__StartOtherwise(CGameMgr*) { return 1; }

// Starts the disc error thread on the given stack.
void DiscErrorThread__Start(char* stack, unsigned int size)
{
    DefaultFont__Load("fonts\\karavan");
    OSCreateThread(gDiscErrorThread, DiscErrorThread__Main, 0, stack + size, size, 3, 1);
    OSResumeThread(gDiscErrorThread);
}

// Stops the disc error thread. If it has drawn a message, the screen is black for two frames.
void DiscErrorThread__Stop()
{
    OSCancelThread(gDiscErrorThread);
    if (gDiscErrorShown) {
        VISetBlack(1);
        VIFlush();
        Gfx__EndFrame(0);
        Gfx__EndFrame(0);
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
            gDiscErrorShown = 1;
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

// Called when a level is left for the title screen or the main menu.
void CGameMgr__OnQuitToTitle(CGameMgr*) {}

// Loads the animations and scripts of the avatar.
int CGameMgr__LoadAvatarData(CGameMgr* self)
{
    CGameMgr__LoadPersistentAnimations(self, "players\\dave\\dave.mdb");
    CGameMgr__LoadPersistentAnimScript(self, "players\\dave\\dave.sdb");
    CGameMgr__LoadPersistentAnimScript(self, "players\\dave\\dave2.sdb");
    SceneMgr__ReserveBuckets(1, 1, 1, 1, 1);
}

// Dropped by the linker of the original, which kept the texts and numbers. The code is a guess.
void CGameMgr__Dropped2(CGameMgr* self, int guise)
{
    DebugPrintf("TAKGEOMETRY");
    switch (guise) {
    case SPIRIT_NONE: CGameMgr__LoadPersistentDatabase(self, "players\\dave\\dave.dbl"); break;
    case SPIRIT_JAGUAR: CGameMgr__LoadPersistentDatabase(self, "players\\dave\\TakCat.dbl"); break;
    case SPIRIT_DRAGON: CGameMgr__LoadPersistentDatabase(self, "players\\dave\\TakDragon.dbl"); break;
    case SPIRIT_PIRANHA: CGameMgr__LoadPersistentDatabase(self, "players\\dave\\TakPiranha.dbl"); break;
    case SPIRIT_EAGLE: CGameMgr__LoadPersistentDatabase(self, "players\\dave\\TakEagle.dbl"); break;
    }
    gTime.Tick();
    UiAnimator__UpdateAll((float)gTime.delta * 0.001f);
}

// Model of the guise the avatar wears.
ModelRef* CGameMgr__GetGuiseModel(CGameMgr* self)
{
    static ModelRef model;
    Database__ResolveRootObject(&model, (DatabaseFile*)self->guiseData, 0);
    return &model;
}
}

#include "math/plain_calls_end.h"
