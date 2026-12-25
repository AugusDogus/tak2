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

    // Not the plain new and delete: the extra inline calls make the loop of fn_80053DDC come out right.
    void* operator new(unsigned int size) { return Heap_New(size); }
    void operator delete(void* p) { Heap_Delete(p); }
};

extern "C" {
extern S32 lbl_80404ED4;                // the disc error thread has drawn a message
extern S32 lbl_80404EE4;                // either of these two skips the title screen
extern S32 lbl_80404EE8;
extern GP(char) lbl_80404F48;           // stack of the loading threads, 0x2000 bytes
extern ModelRef lbl_80405B78;           // result of fn_80053F38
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

Font* DefaultFont() asm("fn_802C792C");
void SetGameTitle(const char* title) asm("fn_801B8B48");
void SetClearColor(Color color) asm("fn_802B3F84");
void* LoadDatabase(const char* name, int, int) asm("dblLoad");
int LoadModel(LoadContext* context, const char* name, const char* directory, int) asm("LoadModelDBL");
void LoadVoiceOverList(VoiceOverDB* db, const char* name) asm("fn_800330A4");
int PlayMovies(void* queue, char* (*errorText)(unsigned int)) asm("fn_802384E8");
// The caller sets no argument for the volume: it is still in f1 from fn_8025BB94.
int SetDialogVolumeToSfx(void* sound) asm("Audio__SetMasterDialogVolume");

int fn_80053710();
void fn_800537C4(CGameMgr* self);
void fn_8005389C(CGameMgr* self);
void* fn_80053B90(CGameMgr* self, const char* name);
void fn_80053BD4(CGameMgr* self, const char* name, void* data, int size);
void fn_80053C10(CGameMgr* self, const char* name);
void fn_80053C60(CGameMgr* self, const char* name);
int fn_80053CB8(CGameMgr* self, const char* name);
int fn_80053D10(CGameMgr* self);
void fn_80053D18(char* stack, unsigned int size);
void fn_80053D80();
void* fn_80053DDC(void*);
int fn_80053ECC(CGameMgr* self);
void fn_80055000(PersistentData* self, const char* name, int value);
int fn_80055030(PersistentData* self, const char* name, int n);
}

static inline int GetDiscError() { return DVD__MapStatusToFileError(DVDGetDriveStatus(), 0); }
static inline void DrawFrame() { fn_80299188(); }
static inline void DrawMenus()
{
    fn_802D2420();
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
    if (!fn_80053710()) return 0;
    CEngine* engine = gEngine;
    unk_010C = zero;
    fn_801C02D0(lbl_80391720, "fonts\\Karavan.dbl");
    unsigned int titleShown = 0;        // time in milliseconds
    fn_80053BD4(this, "fonts\\Karavan.fnt", lbl_803963C0, sizeof(FontFile));
    Database__FinalizeRegistration();
    fn_80053BD4(this, "jjgcn.ico", lbl_80397FE0, 0x1460);
    fn_802C78D8("fonts\\karavan");
    Database__SetPersistent(DefaultFont()->textures, 1);
    Database__FinalizeRegistration();
    gGfxContext->keepMaterials = 1;
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        fn_802BEF44();
        fn_801B88C8();
        int black = titleShown;
        fn_802B3F84(&black);
        fn_802B3F94(1);
        for (int i = 0; i <= 3; i++) {
            fn_80299188();
            unsigned int start = fn_801BC6C4();
            while (fn_801BC6C4() - start < 50) {}
        }
        gRequestedLevel[0] = -1;
        currentState = new TitleState(this, &setup);
        currentState->Init();
        currentState->Update();
        fn_80299188();
        fn_801B88C8();
        gGfxContext->keepMaterials = 0;
        titleShown = fn_801BC6C4();
        delete currentState;
        currentState = 0;
        fn_802C7904();
        fn_80272310();
    }
    CSoundMgr* sound = gSound;
    strcpy(sound->path, "english\\");
    fn_802601BC(&sound->dialog, sound->path);
    fn_801AC1EC(engine);
    fn_80093D68();
    fn_80099628();
    fn_8002F9E4();
    dinkyTemple = new DinkyTemple;
    fn_80052B68((char*)this);
    saveGame = (SaveGame*)fn_80070E4C((char*)Heap_New(sizeof(SaveGame)));
    cutscenePlayer = new CutscenePlayer;
    nextIdleMovie = 0;
    fn_80053D18(lbl_80404F48, 0x2000);
    unsigned int start = fn_801BC6C4();
    while (fn_801BC6C4() - start < 1250) {}
    fn_8005389C(this);
    fn_80053D80();
    fn_80055868(&loadingScreen);
    unk_00E0 = 1;
    unk_00EC = 0;
    twoPlayers = zero;
    gGfx->Initialize("jjgcn.ico", "Bigjuj0_2003.hdr", 1);
    SetGameTitle("Tak 2: The Staff of Dreams");
    Audio__SetMasterSfxVolume(gSound, 0.7f);
    Audio__SetMasterMusicVolume(gSound, 0.7f);
    CSoundMgr* volumes = gSound;
    fn_8025BB94(volumes);
    SetDialogVolumeToSfx(volumes);
    // The characters of the mini games that are unlocked from the start.
    fn_80055030(&persistentData, "dinkyChar_jibolba", 1);
    fn_80055030(&persistentData, "dinkyChar_dave2", 1);
    fn_80055030(&persistentData, "dinkyChar_flora", 1);
    for (unsigned int i = 0; i < gInput->GetNumDevices(); i++) gInput->GetDevice(i)->rumbleOn = 1;
    GameSetup* s = &setup;
    s->sfxVolume = fn_8025BB94(gSound);
    s->musicVolume = fn_8025BC04(gSound);
    s->stereo = 1;
    for (unsigned int i = 0; i < 2; i++) setup.rumble[i] = 1;
    if (unk_0158 != -1) return fn_80053D10(this);
    fn_800537C4(this);
    currentState = new TitleState(this, &setup);
    if (!GameApp__SetCurrentLoop(this, currentState)) return 0;
    if (titleShown) ((TitleState*)(AppState*)currentState)->timeLeft -= (float)(fn_801BC6C4() - titleShown) * 0.001f;
    return 1;
}

int CGameMgr::Shutdown()
{
    fn_801C0320();
    fn_8003AC08((char*)(CutscenePlayer*)cutscenePlayer, 1);
    File__DestroyAll(1);
    return 1;
}

// Replaces the current state. A level that is a movie is played here, until a real level follows.
void CGameMgr::SetMode(int mode)
{
    if (currentState) delete currentState;
    currentState = 0;
    fn_80272310();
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
        fn_802C78D8("fonts\\karavan");
        PlayMovies(movies, fn_8004F378);
        while (!done && fn_802386CC(movies, &done)) {}
        fn_802388AC(movies);
        if (movies) FmvQueue__Destroy(movies, 3);
        fn_802C7904();
        currentState = new CWorld(this, &setup);
        ClearUnk24(&setup);
        break;
    }
    case kLevel: {
        currentState = new CWorld(this, &setup);
        if (lbl_803C64B4.level == LEVEL_INTRO && setup.state == SETUP_MAIN_MENU) {
            lbl_803C64B4.level = LEVEL_TAK2_INTRO;
            fn_80070D2C(currentState, 0);
        }
        while (gLevels[lbl_803C64B4.level].flags & LEVEL_IS_MOVIE) {
            fn_802C78D8("fonts\\karavan");
            void* movies = FmvQueue__Construct(Heap_New(sizeof(FmvQueue)));
            S32 done = 0;
            ApplyVolume(&setup);
            if (lbl_803C64B4.level == LEVEL_TAK2_INTRO) FmvQueue__AddMovie(movies, gLevels[lbl_803C64B4.level].name, 1);
            else FmvQueue__AddMovie(movies, gLevels[lbl_803C64B4.level].name, 0);
            fn_80055000(&gGame->persistentData, gLevels[lbl_803C64B4.level].name, 1);
            PlayMovies(movies, fn_8004F378);
            while (!done && fn_802386CC(movies, &done)) {}
            fn_802388AC(movies);
            if (movies) FmvQueue__Destroy(movies, 3);
            fn_802C7904();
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
int fn_80053710()
{
    float nearZ = 0.05f;
    float farZ = 500.0f;
    Color color = { 0x94, 0xB0, 0xB4, 0 };
    fn_802B3F14(nearZ);
    fn_802B3F20(farZ);
    SetClearColor(color);
    fn_802B3F50(1);             // fog on
    fn_802B3F38(farZ * 0.4f);   // from here
    fn_802B3F44(farZ);          // to here
    fn_802B3F6C(0);             // mode
    fn_802B3F78(0.8f);          // density
    fn_802B3F5C(color);
    return 1;
}

// Resets the settings for a new game with one player.
void fn_800537C4(CGameMgr* self)
{
    lbl_803C64B4.previous = lbl_803C64B4.level;
    CGameMgr* game = gGame;
    lbl_803C64B4.characters[0] = self->setup.characters[0] = game->characters[0];
    lbl_803C64B4.characters[1] = self->setup.characters[1] = game->characters[1];
    self->setup.numPlayers = 1;
    self->setup.unk_00 = 0;
    self->setup.unk_24 = 0;
    self->setup.numExtraActors = 0;
    fn_80055000(&self->persistentData, "phase", self->startPhase);
}

// Id of a level by its directory or movie name, -1 if there is none.
int CGameMgr_FindLevel(CGameMgr*, const char* name)
{
    for (int i = 0; i <= LEVEL_PNRIFT3; i++)
        if (!strcasecmp(gLevels[i].name, name)) return gLevels[i].id;
    return -1;
}

// Loads the data that stays in memory for the whole game.
void fn_8005389C(CGameMgr* self)
{
    int one = 1;
    gGfxContext->keepMaterials = one;
    void* preload = fn_80055E38(&self->loadingScreen, "preload");
    if (preload) Database__SetPersistent(preload, 1);
    LoadContext__SetBasePath(&gDataPath, "");
    Sfx_Init2D("m\\menu", 4);
    fn_80053B90(self, "MiscObj\\BoneInfo.dbl");
    fn_801CADA8(&gDataPath);
    LoadContext__SetBasePath(&gDataPath, "\0");     // not the "" above: the game has a second empty text here
    fn_80053B90(self, "shell\\gadgets.dbl");
    fn_80053B90(self, "Shell\\shell.dbl");
    fn_80053B90(self, "fluff\\Loading.dbl");
    fn_80053B90(self, "fluff\\inventoryicons_gcn.dbl");
    fn_80053B90(self, "Flares\\flares.dbl");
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
    fn_80053CB8(self, "environ\\stink\\stink.adb");
    fn_80053CB8(self, "environ\\bees\\bees.adb");
    fn_80053ECC(self);
    fn_80053B90(self, "particles\\Tak2Particles.dbl");
    fn_802BEF44();
    Database__FinalizeRegistration();
    gGfxContext->keepMaterials = 0;
    LoadVoiceOverList(&gVoiceOver, "VoiceOvr/VoiceOverDB.tup");
    self->unk_0150 = one;
}

// Loads a database that stays in memory.
void* fn_80053B90(CGameMgr*, const char* name)
{
    void* database = LoadDatabase(name, 0, 0);
    Database__SetPersistent(database, 1);
    return database;
}

// Registers a built-in file that is kept, so that opening `name` reads the data in memory.
void fn_80053BD4(CGameMgr*, const char* name, void* data, int size)
{
    File* file = (File*)fn_801BFD8C(name, data, size);
    if (file) file->persistent = 1;
}

// Loads a database with animations that stays in memory.
void fn_80053C10(CGameMgr*, const char* name)
{
    Database__SetPersistent(LoadDatabase(name, 0, 0), 1);
    AnimationTable__Load(name, 0, 0);
}

// Loads and registers an animation script that stays in memory. The actor is not used: the last argument is 0.
void fn_80053C60(CGameMgr*, const char* name)
{
    Database__SetPersistent(LoadDatabase(name, 0, 0), 1);
    char actor[sizeof(ts_Actor)];
    AnimScript__LoadThread(actor, TS_THREAD_ANIM, name, kChunkAnimScript, 0);
}

// The same for the AI script of an object.
int fn_80053CB8(CGameMgr*, const char* name)
{
    Database__SetPersistent(LoadDatabase(name, 0, 0), 1);
    char actor[sizeof(ts_Actor)];
    AnimScript__LoadThread(actor, TS_THREAD_AI, name, kChunkAiScript, 0);
}

int fn_80053D10(CGameMgr*) { return 1; }

// Starts the disc error thread on the given stack.
void fn_80053D18(char* stack, unsigned int size)
{
    fn_802C78D8("fonts\\karavan");
    OSCreateThread(lbl_803C6B70, (void*)fn_80053DDC, 0, stack + size, size, 3, 1);
    OSResumeThread(lbl_803C6B70);
}

// Stops the disc error thread. If it has drawn a message, the screen is black for two frames.
void fn_80053D80()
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
void* fn_80053DDC(void*)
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
            message->text.SetText(fn_8004F378(error));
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
int fn_80053ECC(CGameMgr* self)
{
    fn_80053C10(self, "players\\dave\\dave.mdb");
    fn_80053C60(self, "players\\dave\\dave.sdb");
    fn_80053C60(self, "players\\dave\\dave2.sdb");
    fn_8029B6DC(1, 1, 1, 1, 1);
}

// Model of the guise the avatar wears.
ModelRef* fn_80053F38(CGameMgr* self)
{
    Database__ResolveRootObject(&lbl_80405B78, (int)(void*)self->guiseData, 0);
    return &lbl_80405B78;
}
}
