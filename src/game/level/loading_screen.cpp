// The loading screen: Tak moves along a path while a level loads, and the first pad plays with him. A thread of its own draws the
// frames and shows the messages of the disc drive. Also loads the level archives and the models of the player.
#define OWNS_800554B4
#include "game/functions.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/light.h"
#include "game/model.h"
#include "game/script.h"
#include "game/text.h"
#include "game/texture.h"
#include "game/world.h"

enum {
    kThreadStackSize = 0x2000,
    kThreadPriority = 14
};
enum { kLoadingSprites = 1 };           // group of the screen quads of the loading screen
enum {
    kNormalAnimation = 0x3E8000B,
    kOtherAnimation = 0x3E80001
};
enum { kRightFootFrame = 7, kLeftFootFrame = 15 };      // of the animations: a foot touches the ground

// The message about the disc drive, over the darkened screen.
struct DiscMessage {
    MenuItem background;
    TextItem text;

    DiscMessage() {
        background.Reset();
        background.AddChild(&text);
    }
};

// Screen quads of the loading screen.
struct LoadingQuads {
    S32 unk_0;
    GP(void) progress;                  // covers the part of the bar that is still to come; never set
    S32 unk_8;
    S32 unk_C;
};

// What the scene draws: one instance.
struct LoadingSceneRoot {
    GP(ts_Actor) instance;
    char unk_04[0x10];
    U32 flags;                          // 0x14, 0x40000000: hidden
};

struct Quad {
    Vec3f corners[4];
};

extern "C" {
// Drawing thread
extern char lbl_804048C0[];             // the thread
extern GP(char) lbl_80404F48;           // its stack
extern char lbl_80404BD8[];             // queues: start drawing
extern char lbl_80404BF8[];             // stop drawing
extern char lbl_80404C18[];             // drawing has stopped
extern S32 lbl_804063E4[2];             // buffers of the queues
extern S32 lbl_804063EC[2];
extern GP(DiscMessage) lbl_80406400;
extern S32 lbl_804063FC;                // frames until a disc message may appear
extern S32 lbl_80404F40;                // a disc message is shown, the scene stands still
extern S32 lbl_80404F44;                // the scene is complete
extern S32 lbl_80404F00;                // the loading screen is on

// Scene
extern S32 lbl_80404F18;                // database with the textures
extern LoadingQuads lbl_804048B0;
extern Quad lbl_803C57BC;               // corners of the progress bar
extern U32 lbl_8040639C;                // scene handle
extern Vec3f lbl_803C571C;              // eye of the camera
extern Vec3f lbl_803C5728;              // its target
extern char lbl_803C5734[];             // its matrix
extern LoadingSceneRoot lbl_803C5774;
extern S32 lbl_804063A0;                // light from the ball
extern S32 lbl_804063A4;                // light from the other side
extern F32 lbl_804063AC;                // expected length of the loading, seconds
extern U32 lbl_804063A8;                // time of the last frame, milliseconds
extern F32 lbl_804063B0;                // seconds since the start

// Tak
extern ts_Actor lbl_803C5544;
extern Vec3f lbl_803C5710;              // his place
extern S32 lbl_804063D0;                // he runs from right to left
extern F32 lbl_804063C8;                // place on the path, 0 to 1
extern F32 lbl_804063CC;                // speed on the path, per second
extern F32 lbl_804063D4;                // the normal one
extern S32 lbl_804063C0;                // plays kNormalAnimation
extern S32 lbl_804063C4;                // A is held: slow motion
extern S32 lbl_804063BC;                // frame of the next step
extern S32 lbl_804063B4;                // both steps are done, the animation has to start again
extern S32 lbl_804063B8;                // frame of the animation in the last frame
extern GP(Bone) lbl_80404F1C;           // neck
extern GP(Bone) lbl_80404F20;           // left foot
extern GP(Bone) lbl_80404F24;           // right foot
extern GP(Bone) lbl_80404F28;           // left hand
extern GP(Bone) lbl_80404F2C;           // right hand
extern U8 lbl_80404F30;                 // number of the left foot
extern U8 lbl_80404F31;                 // of the right foot
extern F32 lbl_80404F34;                // size of the head
extern F32 lbl_80404F38;                // of the feet
extern F32 lbl_80404F3C;                // of the hands

// Particles
extern GP(void) lbl_80404F04;           // emitter of the ball that flies around him
extern GP(void) lbl_80404F08;           // of the stars
extern GP(void) lbl_80404F0C;           // of two trails of sparks
extern GP(void) lbl_80404F10;
extern GP(void) lbl_80404F14;           // never created
extern Vec3f lbl_803C578C;              // place of the ball
extern Vec3f lbl_803C5798;              // of the trails
extern Vec3f lbl_803C57A4;
extern F32 lbl_80405BB4;                // angles of the ball around him: from the top, 0 to pi
extern F32 lbl_80405BB8;                // about the y axis
extern Vec2f ballAngles asm("lbl_80405BB4");    // both; the two functions that use them need different types
extern F32 lbl_804063D8;                // place of the trails on the path
extern S32 lbl_804063DC;                // the trails are on
extern S32 lbl_804063E0;                // not used

extern S32 lbl_80405F88;                // state of the random numbers
extern Vec3f lbl_803D613C;              // zero
extern Vec3f lbl_803D6148;              // y axis
extern const char* lbl_8039A314[];      // files of the characters
extern PathRemap lbl_8039A52C[];        // names in an archive: .fnt is .dbf and so on

int DVDGetDriveStatus();
int OSSuspendThread(void*);
int OSResumeThread(void*);
void VIWaitForRetrace();
TextureAnim* CreateTextureAnim(TextureAnim*, TextureSet*, TextureAnimFile*, int, int) asm("TextureAnim__Init");
int AnimationFrame(AnimPlayer*) asm("AnimPlayer__GetFrame");

void LoadingScreen__DestroyTak(LoadingScreen* self);
void* LoadingScreen__ThreadMain(void*);
int LoadingScreen__EndFrameHook();
void* LoadingScreen__LoadGuiseModel(LoadingScreen* self, int guise);
void* LoadingScreen__LoadCharacterModel(LoadingScreen* self, int character);
void LoadingScreen__CreateTak(LoadingScreen* self, void* database);
void LoadingScreen__DrawFrame();
int LoadingScreen__DrawSpritesHook();
Vec3f LoadingScreen__PathPoint(float t);
}

LoadingScreen::LoadingScreen() {
    lbl_80404F44 = 0;
    lbl_80404F00 = 0;
    if (!lbl_80404F48) {
        Heap__SetNextAlign(32);
        lbl_80404F48 = new char[kThreadStackSize];
        MemDebugStub(lbl_80404F48);
    }
}

LoadingScreen::~LoadingScreen() {}

// Starts the drawing thread, which waits for the first message.
extern "C" void LoadingScreen__StartThread(LoadingScreen*) {
    OSCreateThread(lbl_804048C0, (void*)LoadingScreen__ThreadMain, 0, lbl_80404F48 + kThreadStackSize, kThreadStackSize, kThreadPriority, 1);
    OSInitMessageQueue(lbl_80404BD8, lbl_804063E4, 2);
    OSInitMessageQueue(lbl_80404BF8, lbl_804063EC, 2);
    OSInitMessageQueue(lbl_80404C18, lbl_804063EC, 2);      // the same buffer as the queue above
    OSResumeThread(lbl_804048C0);
}

static inline void SetTranslation(Mtx44& mtx, const Vec3f& pos) {
    mtx.m[0][0] = 1.0f; mtx.m[0][1] = 0.0f; mtx.m[0][2] = 0.0f; mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = 0.0f; mtx.m[1][1] = 1.0f; mtx.m[1][2] = 0.0f; mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = 0.0f; mtx.m[2][1] = 0.0f; mtx.m[2][2] = 1.0f; mtx.m[2][3] = 0.0f;
    mtx.m[3][3] = 1.0f;
    mtx.SetPos(pos);
}

// Creates Tak at the left end of the path, with the model of a database.
void LoadingScreen__CreateTak(LoadingScreen*, void* database) {
    Instance__Initialize((char*)&lbl_803C5544, 0, 0);
    ModelRef ref;
    Database__ResolveRootObject(&ref, (int)database, 0);
    ts_Actor* tak = &lbl_803C5544;
    strcpy(tak->actorInfo.name, "LoadingTak");
    tak->model = ref.model;
    tak->alpha = 1.0f;
    TextureSet* textures = ref.model->textures;
    TextureAnimFile* anim = textures->anims.head;
    if (anim) {
        tak->textureAnim = CreateTextureAnim((TextureAnim*)::operator new(sizeof(TextureAnim)), textures, anim, 0, -1);
        TextureAnim__SetFrame(tak->textureAnim, 15);
    }
    RenderInstance__AllocInstanceData(tak);
    tak->mixer = (AnimMixer*)AnimMixer__Create(1, (int)tak->skeleton);
    AnimationTable__Load("players\\dave\\dave.mdb", (int)tak, 0);
    lbl_803C5710.x = -2.2f;
    lbl_803C5710.y = 0.0f;
    lbl_803C5710.z = 0.0f;
    lbl_804063D0 = Rand__IntInclusive(&lbl_80405F88, 100) <= 49;
    SetTranslation(tak->mtx, lbl_803C5710);
}

// Frees what LoadingScreen__CreateTak created.
void LoadingScreen__DestroyTak(LoadingScreen*) {
    RenderInstance__FreeInstanceData(&lbl_803C5544);
    if (lbl_803C5544.mixer) {
        AnimMixer__Destroy(lbl_803C5544.mixer);
        lbl_803C5544.mixer = 0;
    }
    if (lbl_803C5544.textureAnim) {
        TextureAnim__dtor(lbl_803C5544.textureAnim, 3);
        lbl_803C5544.textureAnim = 0;
    }
}

static inline void StepToZero(S32& value, int step) {
    int zero = 0;
    if (value > zero) {
        value -= step;
        if (value < zero) value = zero;
    } else if (value < zero) {
        value += step;
        if (value > zero) value = zero;
    }
}

// The drawing thread: draws frames from the start message to the stop message, then answers. An error of the disc drive
// is shown from the 10th frame on.
void* LoadingScreen__ThreadMain(void*) {
    for (;;) {
        void* message;
        OSReceiveMessage(lbl_80404BD8, &message, 1);
        DiscMessage* box = new DiscMessage;
        box->background.SetTexture(((Font*)DefaultFont__Get())->textures, kNoImage, 0, 1, 1);
        box->background.SetCornerColor(0, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetCornerColor(1, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetCornerColor(2, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetCornerColor(3, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetPos(0.0f, 0.0f);
        box->background.SetWidth((float)gScreenWidth.width);
        box->background.SetHeight((float)gScreenWidth.height);
        box->background.SetLayer(0x8064);
        box->text.Reset();
        lbl_80406400 = box;
        box->text.SetPivot(0.5f, 0.5f);
        lbl_80406400->text.SetScreenPos(0.5f, 0.5f);
        lbl_80406400->text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        lbl_80406400->text.ClearText();
        lbl_80406400->text.SetWrapWidth(512.0f);
        lbl_80406400->background.Hide();
        lbl_80406400->background.Draw();
        lbl_804063FC = 10;
        lbl_80404F40 = 0;
        do {
            int error = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
            if (!error) {
                lbl_80406400->background.Hide();
                lbl_80404F40 = error;
            } else if (!lbl_804063FC) {
                lbl_80406400->text.SetText(GetDiscErrorText(error));
                lbl_80406400->background.Show();
                lbl_80404F40 = 1;
            }
            StepToZero(lbl_804063FC, 1);
            Database__SaveQuery();
            LoadingScreen__DrawFrame();
        } while (!OSReceiveMessage(lbl_80404BF8, &message, 0));
        delete lbl_80406400;
        OSSendMessage(lbl_80404C18, message, 0);
    }
}

// Hook at the end of a frame: gives the database lookup back its state, which the drawing thread saved.
int LoadingScreen__EndFrameHook() {
    Database__RestoreQuery();
    return 1;
}

// Loads the archive DBUS\NAME.dbu of a level and waits for it. When there is one, only files that are loaded are
// used from then on, and names are changed as lbl_8039A52C says.
extern "C" void* LoadingScreen__LoadLevelArchive(LoadingScreen*, const char* name) {
    char path[0x68];
    int size, data;
    int result[2];
    sprintf(path, "DBUS/%s.dbu", name);
    void* file = UberFile__OpenAsync(path, &size, &data);
    while (FileHandle__WaitForCompletion(file, 0, 0, 0, result) != 1) {}
    FileHandle__Close(file, 0);
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileCompact);
    DBFileMgr__SetFlags(kDbFileShrink);
    DBFileMgr__SetFlags(kDbFileKeepAlignment);
    void* database = (void*)Database__LoadFromMemory(path, size, data, 0, 0, 0);
    DBFileMgr__PopFlags();
    if (!database) {
        lbl_80405680 = 0;
    } else {
        DBFileMgr__SetFlags(kDbFileLoadedOnly);
        lbl_80405680 = lbl_8039A52C;
    }
    return database;
}

// Loads the model of Tak or of the animal that he has become.
void* LoadingScreen__LoadGuiseModel(LoadingScreen*, int guise) {
    gGame->guise = guise;
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileShrink);
    void* database;
    switch (guise) {
    case 0:
    default: database = (void*)dblLoad("players\\dave\\dave.dbl", 0, 0); break;
    case 1: database = (void*)dblLoad("players\\dave\\TakCat.dbl", 0, 0); break;
    case 2: database = (void*)dblLoad("players\\dave\\TakDragon.dbl", 0, 0); break;
    case 4: database = (void*)dblLoad("players\\dave\\TakPiranha.dbl", 0, 0); break;
    case 8: database = (void*)dblLoad("players\\dave\\TakEagle.dbl", 0, 0); break;
    }
    DBFileMgr__PopFlags();
    gGame->guiseData = database;
    return database;
}

// Loads the model of a character of the mini games.
void* LoadingScreen__LoadCharacterModel(LoadingScreen*, int character) {
    char name[0x100];
    sprintf(name, "players\\dave\\%s.dbl", lbl_8039A314[character]);
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileShrink);
    void* database = (void*)dblLoad(name, 0, 0);
    DBFileMgr__PopFlags();
    return database;
}

extern S32 barCornersReady asm("lbl_80405B80");
extern Vec3f barCorners[4] asm("lbl_803BF208");

// Starts the loading screen for a level that is expected to load in loadTime seconds, and loads the models of the players.
extern "C" void LoadingScreen__Begin(LoadingScreen* self, float loadTime) {
    lbl_80404F44 = 0;
    lbl_804063AC = loadTime * 0.8f;
    lbl_80404F00 = 1;
    lbl_80404F18 = dblLoad("fluff\\Loading.dbl", 0, 0);
    EffectHandle__SelectTextureSet(lbl_80404F18);
    if (!barCornersReady) {
        barCornersReady = 1;
        Vec3f* corner = barCorners;
        corner->Set(0.3f, 0.73f, 0.0f);
        corner++;
        corner->Set(0.7f, 0.73f, 0.0f);
        corner++;
        corner->Set(0.7f, 0.93f, 0.0f);
        corner++;
        corner->Set(0.3f, 0.93f, 0.0f);
    }
    lbl_803C57BC = *(Quad*)barCorners;
    lbl_804048B0.unk_0 = EffectHandle__Create(0, kLoadingSprites, 1, 0x38, barCorners, 0, 0, -1);
    lbl_804048B0.unk_8 = EffectHandle__Create(1, kLoadingSprites, 3, 0x38, barCorners, 0, 0, -1);

    lbl_803C571C.Set(0.0f, 0.5f, 2.2f);
    lbl_803C5728.Set(0.0f, 0.5f, 0.0f);
    Matrix__LookAt(&lbl_803C571C, &lbl_803C5728, &lbl_803D6148, lbl_803C5734);
    SceneMgr__UseReservedBuckets(1);
    lbl_8040639C = SceneMgr__CreateScene(lbl_803C5734, kSceneScreen, 0);
    SceneNode__Init(&lbl_803C5774);
    lbl_803C5774.flags |= 0x40000000;
    SceneMgr__SetSceneTree(&lbl_803C5774, 0, 0);
    View* view = &((Scene*)SceneMgr__GetScene(lbl_8040639C))->view;
    view->clearColor = Fade__GetColor(0);
    View__SetClearColorEnable(&((Scene*)SceneMgr__GetScene(lbl_8040639C))->view, 1);
    SceneMgr__SetSceneEnabled(lbl_8040639C, 1);
    SceneMgr__SetSceneLocked(lbl_8040639C, 1);
    ShadowMgr__Disable();
    TevMaterial__Bind(gGfxContext, 0xF);
    FrameHook__Set(4, (int)LoadingScreen__EndFrameHook, (char*)self);
    void* message = 0;
    gTime.SetMode(Clock::kNormal);
    lbl_804063A8 = Timer__GetMilliseconds();
    lbl_804063B0 = 0.0f;
    OSSendMessage(lbl_80404BD8, message, 0);

    GameSetup* setup = &gGame->setup;
    void* model;
    if (!setup->characters[0]) model = LoadingScreen__LoadGuiseModel(self, CPersistentData__GetInt((char*)&gGame->persistentData, "takanimal"));
    else model = LoadingScreen__LoadCharacterModel(self, setup->characters[0]);
    LoadingScreen__CreateTak(self, model);
    lbl_80404F30 = 0xFF;
    lbl_80404F31 = 0xFF;
    lbl_80404F1C = 0;
    lbl_80404F20 = 0;
    lbl_80404F24 = 0;
    lbl_80404F28 = 0;
    lbl_80404F2C = 0;
    Bone__ResetHierarchyAndUpdate(lbl_803C5544.skeleton->bones);
    lbl_80404F34 = 1.0f;
    lbl_804063AC = loadTime;
    lbl_804063C8 = 0.0f;
    lbl_804063CC = 1.0f / loadTime;
    lbl_804063D4 = 1.0f / loadTime;
    AnimScript__StartAnimation(&lbl_803C5544, kNormalAnimation, 0, kAnimKeepFrame, -1);
    AnimMixer__Update(lbl_803C5544.mixer, 1, 1);
    lbl_804063BC = kRightFootFrame;
    lbl_804063C0 = 1;
    lbl_804063C4 = 0;
    lbl_804063B4 = 0;
    lbl_804063B8 = 0;

    lbl_80404F08 = (void*)ParticleEmitter__Create("LoadBGStars", &lbl_803D613C, 0, 0, 0, 0, 1, 0, -1);
    if (lbl_80404F08) Emitter__SetAlwaysActive((unsigned)lbl_80404F08);
    lbl_80404F0C = (void*)ParticleEmitter__Create("barrelexp_sparktrail", &lbl_803C5798, 0, 0, 0, 0, 0, 0, -1);
    if (lbl_80404F0C) {
        Emitter__Deactivate((U32)lbl_80404F0C);
        Emitter__SetAlwaysActive((unsigned)lbl_80404F0C);
    }
    lbl_80404F10 = (void*)ParticleEmitter__Create("barrelexp_sparktrail", &lbl_803C57A4, 0, 0, 0, 0, 0, 0, -1);
    if (lbl_80404F10) {
        Emitter__Deactivate((U32)lbl_80404F10);
        Emitter__SetAlwaysActive((unsigned)lbl_80404F10);
    }
    lbl_804063D8 = 0.0f;
    lbl_804063DC = 0;
    lbl_804063E0 = 0;
    lbl_80404F04 = (void*)ParticleEmitter__Create("LoadBall", &lbl_803C578C, 0, 0, 0, 0, 0, 0, -1);
    if (lbl_80404F04) Emitter__SetAlwaysActive((unsigned)lbl_80404F04);

    // The ball starts ahead of him.
    ballAngles.x = (Rand__FloatMax(&lbl_80405F88, 10.0f) + 70.0f) * lbl_80406F88;
    ballAngles.y = lbl_80406F88 * 60.0f;
    if (lbl_804063D0) ballAngles.y = -ballAngles.y;
    Mat33 turn;
    turn.SetRotX(ballAngles.x);
    turn.RotateY(ballAngles.y);
    lbl_803C578C = lbl_803D6148 * turn;
    lbl_803C578C *= 1.2f;
    lbl_803C578C += lbl_803C5710;
    lbl_803C578C.y += 0.5f;

    ParticleMgr__SetSuspended(1);
    F32 ambient[3] = { 0.2f, 0.2f, 0.2f };
    SceneLights__SetAmbientColor(ambient);
    HwLight light;
    light.flags = kHwLight_On | kHwLight_Directional;
    light.pos.Set(0.0f, 1.0f, 0.0f);
    light.color.x = 0.5f;
    light.color.y = 0.8f;
    light.color.z = 0.7f;
    lbl_804063A0 = SceneLights__AddLight(&light);
    light.color.x = 0.6f;
    light.color.y = 0.6f;
    light.color.z = 0.4f;
    lbl_804063A4 = SceneLights__AddLight(&light);
    lbl_803C5774.instance = &lbl_803C5544;
    lbl_80404F44 = 1;
    lbl_803C5774.flags &= ~0x40000000;
    if (setup->numPlayers == 2) LoadingScreen__LoadCharacterModel(self, setup->characters[1]);
}

// Ends the loading screen: fades it out, waits until the drawing thread has stopped, and frees everything.
extern "C" void LoadingScreen__End(LoadingScreen* self) {
    OSSuspendThread(lbl_804048C0);
    LoadingQuads* quads = &lbl_804048B0;
    if (quads->progress) {
        EffectHandle__Release((int)quads->progress);
        quads->progress = 0;
    }
    Fade__StartOutPreset(0, 0, 0);
    Fade__UpdateAll();
    OSResumeThread(lbl_804048C0);
    while (Fade__IsActive(0)) VIWaitForRetrace();
    void* message = 0;
    OSSendMessage(lbl_80404BF8, 0, 1);
    OSReceiveMessage(lbl_80404C18, &message, 1);
    TevMaterial__Bind(gGfxContext, 0xF);
    FrameHook__Clear(4);
    // The bones get their normal size back.
    Bone__SetScale(lbl_80404F1C, 1.0f);
    Bone__SetScale(lbl_80404F20, 1.0f);
    Bone__SetScale(lbl_80404F24, 1.0f);
    Bone__SetScale(lbl_80404F28, 1.0f);
    Bone__SetScale(lbl_80404F2C, 1.0f);
    EffectHandle__ReleaseGroup(kLoadingSprites);
    EffectHandle__ForgetTextureSetByName(lbl_80404F18);
    ShadowMgr__Enable();
    if (lbl_80404F04) ParticleEmitter__Kill((U32)lbl_80404F04);
    lbl_80404F04 = 0;
    if (lbl_80404F08) ParticleEmitter__Kill((U32)lbl_80404F08);
    lbl_80404F08 = 0;
    if (lbl_80404F0C) ParticleEmitter__Kill((U32)lbl_80404F0C);
    lbl_80404F0C = 0;
    if (lbl_80404F10) ParticleEmitter__Kill((U32)lbl_80404F10);
    lbl_80404F10 = 0;
    if (lbl_80404F14) ParticleEmitter__Kill((U32)lbl_80404F14);
    lbl_80404F14 = 0;
    ParticleMgr__SetSuspended(0);
    SceneMgr__DestroyScene(lbl_8040639C);
    SceneMgr__UseReservedBuckets(0);
    SceneLights__Reset();
    LoadingScreen__DestroyTak(self);
    lbl_80404F00 = 0;
}

// InputDevice::GetAxis in the form that this function needs.
static inline float Axis(InputDevice* pad, int axis) {
    if (pad->axesOn) return pad->axes[axis];
    return 0.0f;
}

// Draws one frame, only in the drawing thread. While the level loads the first pad plays with Tak: the left stick moves
// the ball around him, the right stick changes his head and feet, L and R his hands, A is slow motion, B another
// animation, and Y lights two trails of sparks.
void LoadingScreen__DrawFrame() {
    if (OSGetCurrentThread() != lbl_804048C0) return;
    CInputMgr* input = gInput;
    input->BeginFrame();
    input->EndFrame();
    float dt = 0.0f;
    if (lbl_80404F44) {
        if (!lbl_80404F40) {
            dt = (Timer__GetMilliseconds() - lbl_804063A8) * 0.001f;
            gTime.Tick();
            lbl_804063B0 += dt;
        }
        if (!lbl_80404F1C) {
            Skeleton__FindBoneByName(lbl_803C5544.skeleton, &lbl_80404F1C, "neck");
            Skeleton__FindBoneByName(lbl_803C5544.skeleton, &lbl_80404F20, "footleft");
            Skeleton__FindBoneByName(lbl_803C5544.skeleton, &lbl_80404F24, "footright");
            Skeleton__FindBoneByName(lbl_803C5544.skeleton, &lbl_80404F28, "handleft");
            Skeleton__FindBoneByName(lbl_803C5544.skeleton, &lbl_80404F2C, "handright");
            Skeleton__FindBoneIdByName(lbl_803C5544.skeleton, &lbl_80404F30, "footleft");
            Skeleton__FindBoneIdByName(lbl_803C5544.skeleton, &lbl_80404F31, "footright");
        }

        // Tak's way along the path
        if (lbl_804063C4) {
            if (lbl_804063C0) lbl_804063CC = 0.1f;
            else lbl_804063CC = 0.05f;
        } else {
            lbl_804063CC = lbl_804063D4;
        }
        lbl_804063C8 += lbl_804063CC * dt;
        lbl_804063C8 = Min(1.0f, lbl_804063C8);
        lbl_803C5710 = LoadingScreen__PathPoint(lbl_804063C8);
        Vec3f ahead = LoadingScreen__PathPoint(lbl_804063C8 + 0.01f);
        Vec3f way = ahead - lbl_803C5710;
        float pitch = Atan2(-way.y, LenXZ(way));
        float yaw = Atan2(way.x, way.z);
        lbl_803C5710.z *= 0.3f;

        // Grass flies up where a foot touches the ground.
        int frame = AnimationFrame(&lbl_803C5544.players[0]);
        Vec3f center;
        if (lbl_804063B4) {
            if (frame < lbl_804063B8) lbl_804063B4 = 0;
        } else if (frame >= lbl_804063BC) {
            int foot;
            if (lbl_804063BC == kRightFootFrame) {
                lbl_804063BC = kLeftFootFrame;
                foot = lbl_80404F31;
            } else {
                lbl_804063BC = kRightFootFrame;
                lbl_804063B4 = 1;
                foot = lbl_80404F30;
            }
            Skeleton__GetBoneModelPosition(lbl_803C5544.skeleton, foot, &center);
            center += lbl_803C5710;
            center.y -= 0.14f;
            ParticleMgr__SetSuspended(0);
            ParticleEffect__Spawn("foot_grass", &center, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            ParticleMgr__SetSuspended(1);
        }
        lbl_804063B8 = frame;

        lbl_803C5544.mtx.SetRotX(pitch);
        lbl_803C5544.mtx.RotateY(yaw);
        lbl_803C5544.mtx.SetPos(lbl_803C5710);
        if (lbl_803C5710.x < -2.6000001f) lbl_803C5710.x = -2.6000001f;
        if (lbl_803C5710.x > 2.6000001f) lbl_803C5710.x = 2.6000001f;
        center = lbl_803C5710;
        center.y += 0.5f;

        float stickX, stickY, cStickX, cStickY;
        int slow, other, sparks, shrinkHands, growHands;
        if (gInput->GetFirstDevice()) {
            stickY = Axis(gInput->GetFirstDevice(), PADAXIS_STICK_Y);
            stickX = Axis(gInput->GetFirstDevice(), PADAXIS_STICK_X);
            cStickY = Axis(gInput->GetFirstDevice(), PADAXIS_C_Y);
            cStickX = Axis(gInput->GetFirstDevice(), PADAXIS_C_X);
            slow = gInput->GetFirstDevice()->IsDown(PADKEY_A);
            other = gInput->GetFirstDevice()->IsDown(PADKEY_B);
            sparks = gInput->GetFirstDevice()->IsDown(PADKEY_Y);
            gInput->GetFirstDevice();
            shrinkHands = gInput->GetFirstDevice()->IsDown(PADKEY_L);
            growHands = gInput->GetFirstDevice()->IsDown(PADKEY_R);
        } else {
            stickY = stickX = 0.0f;
            cStickY = cStickX = 0.0f;
            slow = 0;
            other = 0;
            sparks = 0;
            shrinkHands = 0;
            growHands = 0;
        }

        // The ball, 1.2 m from him, sways by 5 degrees.
        { float speed = -stickY * 1.2f; lbl_80405BB4 += dt * speed; }
        if (lbl_80405BB4 < 0.0f) lbl_80405BB4 = 0.0f;
        else if (lbl_80405BB4 > lbl_80406F68) lbl_80405BB4 = lbl_80406F68;
        { float speed = stickX * 1.2f; lbl_80405BB8 += dt * speed; }
        float sway = lbl_80406F88 * 5.0f;
        sway *= cosf(lbl_804063B0 * 2.0f);
        Mat33 turn;
        turn.SetRotX(lbl_80405BB4 + sway);
        turn.RotateY(lbl_80405BB8 + sway);
        lbl_803C578C = lbl_803D6148 * turn;
        lbl_803C578C *= 1.2f;
        lbl_803C578C += center;

        // Sizes of the head, the feet and the hands
        lbl_80404F34 += dt * cStickY;
        if (lbl_80404F34 < 0.7f) lbl_80404F34 = 0.7f;
        else if (lbl_80404F34 > 1.5f) lbl_80404F34 = 1.5f;
        Bone__SetScale(lbl_80404F1C, lbl_80404F34);
        lbl_80404F38 += dt * cStickX;
        if (lbl_80404F38 >= 1.0f) {
            if (lbl_80404F38 > 1.6f) lbl_80404F38 = 1.6f;
        } else {
            lbl_80404F38 = 1.0f;
        }
        Bone__SetScale(lbl_80404F20, lbl_80404F38);
        Bone__SetScale(lbl_80404F24, lbl_80404F38);
        if (growHands) lbl_80404F3C += dt;
        else if (shrinkHands) lbl_80404F3C -= dt;
        if (lbl_80404F3C > 1.4f) lbl_80404F3C = 1.4f;
        if (lbl_80404F3C < 0.8f) lbl_80404F3C = 0.8f;
        Bone__SetScale(lbl_80404F28, lbl_80404F3C);
        Bone__SetScale(lbl_80404F2C, lbl_80404F3C);

        // The trails take two seconds for the path.
        if (sparks) {
            lbl_804063D8 += dt * 0.5f;
            if (lbl_804063D8 >= 1.0f) {
                lbl_804063D8 = 0.0f;
                lbl_804063DC = 0;
            }
            lbl_803C5798 = LoadingScreen__PathPoint(lbl_804063D8);
            lbl_803C57A4 = lbl_803C5798;
            lbl_803C5798.y += 0.1f;
            lbl_803C5798.z -= 0.3f;
            lbl_803C57A4.y -= 0.1f;
            lbl_803C57A4.z += 0.3f;
            if (!lbl_804063DC) {
                if (lbl_80404F0C) Emitter__Activate((U32)lbl_80404F0C);
                if (lbl_80404F10) Emitter__Activate((U32)lbl_80404F10);
                lbl_804063DC = 1;
            }
        } else if (lbl_804063DC) {
            if (lbl_80404F0C) Emitter__Deactivate((U32)lbl_80404F0C);
            if (lbl_80404F10) Emitter__Deactivate((U32)lbl_80404F10);
            lbl_804063DC = 0;
        }

        int normal = other ^ 1;
        bool isNormal = normal != 0;
        if ((lbl_804063C0 && !isNormal) || (!lbl_804063C0 && isNormal)) {
            AnimScript__StartAnimation(&lbl_803C5544, normal ? kNormalAnimation : kOtherAnimation, frame, kAnimKeepFrame | 0x80, -1);
            lbl_804063C0 = normal;
        }
        lbl_804063C4 = slow;
        S16 ticks = (S16)(dt * 300.0f + 0.5f);
        if (slow) ticks = (S16)(dt * 75.0f + 0.5f);
        AnimMixer__Update(lbl_803C5544.mixer, ticks, 1);

        // The ball lights him, and a second light comes from the opposite side.
        Vec3f toBall = lbl_803C578C - center;
        SceneLights__SetLightPos(lbl_804063A0, &toBall);
        Negate(toBall);
        SceneLights__SetLightPos(lbl_804063A4, &toBall);
    }
    lbl_804063A8 = Timer__GetMilliseconds();
    if (lbl_804048B0.progress) {
        if (lbl_804063B0 >= lbl_804063AC) {
            EffectHandle__Release((int)lbl_804048B0.progress);
            lbl_804048B0.progress = 0;
        } else {
            lbl_803C57BC.corners[3].x = lbl_803C57BC.corners[0].x = lbl_804063B0 / lbl_804063AC * 0.39999998f + 0.3f;
        }
    }
    FrameHook__Set(2, (int)LoadingScreen__DrawSpritesHook, 0);
    MenuItem__ClearDrawQueue();
    lbl_80406400->background.Draw();
    MenuItem__DrawQueued();
    ParticleMgr__Update();
    Render__DrawFrame();
    FrameHook__Clear(2);
}

// Hook in the middle of a frame: draws only the quads of the loading screen, and leaves the others for the end. In spite of
// their names EffectHandle__SetFrontPriorityForGroup hides a group and EffectHandle__ClearFrontPriorityForGroup shows it.
int LoadingScreen__DrawSpritesHook() {
    EffectHandle__ClearFrontPriorityForGroup(kLoadingSprites);
    EffectHandle__SetFrontPriorityForGroup(0);
    EffectHandle__DrawAll();
    EffectHandle__SetFrontPriorityForGroup(kLoadingSprites);
    EffectHandle__ClearFrontPriorityForGroup(0);
    return 1;
}

// The point t of the path, 0 to 1: a wave from one side of the screen to the other.
Vec3f LoadingScreen__PathPoint(float t) {
    if (lbl_804063D0) t = 1.0f - t;
    float start = lbl_80406F68 * -0.25f;
    float wave = sinf(t * (lbl_80406F68 * 2.5f - start) + start);
    Vec3f point(t * 4.4f + -2.2f, wave * 0.15f + 0.2f, wave * 0.3f);
    return point;
}
