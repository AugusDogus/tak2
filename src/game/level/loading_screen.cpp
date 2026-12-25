// The loading screen: Tak moves along a path while a level loads, and the first pad plays with him. A thread of its own draws the
// frames and shows the messages of the disc drive. Also loads the level archives and the models of the player.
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
struct DiscMessage_LoadingScreen {
    MenuItem background;
    TextItem text;

    DiscMessage_LoadingScreen() {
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

    LoadingSceneRoot() {}
};

struct Quad {
    Vec3f corners[4];
};

// An angle in radians.
struct Radians {
    F32 v;

    Radians() {}
    Radians& operator=(float a) { v = a; return *this; }
    Radians& operator+=(float a) { v += a; return *this; }
    operator float() const { return v; }
};

// The types of the variables have constructors, which do nothing. So only the whole unit can define them.
#ifdef WHOLE_UNIT
#define CONSTRUCTED
#else
#define CONSTRUCTED extern
#endif

extern "C" {
CONSTRUCTED ts_Actor gLoadingTak;
CONSTRUCTED Vec3f gLoadingTakPos;                // his place
CONSTRUCTED Vec3f gLoadingEye;                   // eye of the camera
CONSTRUCTED Vec3f gLoadingTarget;                // its target
CONSTRUCTED Mtx44 gLoadingCamera;                // its matrix
CONSTRUCTED LoadingSceneRoot gLoadingSceneRoot;
CONSTRUCTED Vec3f gBallPos;                      // place of the ball
CONSTRUCTED Vec3f gSparksPos1;                   // of the trails
CONSTRUCTED Vec3f gSparksPos2;
CONSTRUCTED Vec3f gUnusedLoadingPos;             // never used
CONSTRUCTED Quad gProgressCorners;               // corners of the progress bar
CONSTRUCTED Radians gBallPitch;                // of the ball around him: from the top, 0 to pi
CONSTRUCTED Radians gBallYaw;                  // about the y axis
}
#undef CONSTRUCTED

extern "C" {
// Drawing thread
extern char gLoadingThread[];             // the thread
extern char gLoadingStartQueue[];             // queues: start drawing
extern char gLoadingStopQueue[];             // stop drawing
extern char gLoadingStoppedQueue[];             // drawing has stopped
extern S32 gLoadingStartMessages[2];             // buffers of the queues
extern S32 gLoadingStopMessages[2];
extern GP(DiscMessage_LoadingScreen) gDiscMessage;
extern S32 gDiscMessageDelay;                // frames until a disc message may appear

// Scene
extern LoadingQuads gLoadingQuads;
extern U32 gLoadingScene;                // scene handle
extern S32 gBallLight;                // light from the ball
extern S32 gCounterLight;                // light from the other side
extern F32 gLoadTime;                // expected length of the loading, seconds
extern U32 gLastFrameTime;                // time of the last frame, milliseconds
extern F32 gLoadingTime;                // seconds since the start

// Tak (gLoadingTak)
extern S32 gLoadingTakFromRight;                // he runs from right to left
extern F32 gLoadingTakT;                // place on the path, 0 to 1
extern F32 gLoadingTakSpeed;                // speed on the path, per second
extern F32 gLoadingTakNormalSpeed;                // the normal one
extern S32 gLoadingNormalAnimation;                // plays kNormalAnimation
extern S32 gLoadingSlowMotion;                // A is held: slow motion
extern S32 gNextStepFrame;                // frame of the next step
extern S32 gStepsDone;                // both steps are done, the animation has to start again
extern S32 gLastAnimationFrame;                // frame of the animation in the last frame

// Particles
extern F32 gSparksT;                // place of the trails on the path
extern S32 gSparksOn;                // the trails are on
extern S32 lbl_804063E0;                // not used

S32 gLoadingScreenOn = 0;                    // the loading screen is up
void* gBallEmitter = 0;                      // emitter of the ball that flies around him
void* gStarsEmitter = 0;                     // of the stars
void* gSparksEmitter1 = 0;                   // of two trails of sparks
void* gSparksEmitter2 = 0;
void* gUnusedLoadingEmitter = 0;             // never created
S32 gLoadingTextures = 0;                    // database with the textures
Bone* gLoadingNeck = 0;
Bone* gLoadingFootLeft = 0;
Bone* gLoadingFootRight = 0;
Bone* gLoadingHandLeft = 0;
Bone* gLoadingHandRight = 0;
U8 gLoadingFootLeftId = 0xFF;                // number of the bone
U8 gLoadingFootRightId = 0xFF;
F32 gLoadingHeadScale = 1.0f;
F32 gLoadingFootScale = 1.0f;
F32 gLoadingHandScale = 1.0f;
S32 gDiscMessageShown = 0;                   // a disc message is shown, the scene stands still
S32 gLoadingSceneReady = 0;                  // the scene is complete
char* gLoadingThreadStack = 0;               // stack of the drawing thread
}
static S32 sUnusedAlpha = 255;               // no code uses it

extern "C" {
extern S32 gRandomSeed;                // seed of the random numbers
extern Vec3f kZeroVector;              // zero
extern Vec3f kUpVector;              // y axis

// Names in an archive: .fnt is .dbf and so on.
PathRemap kArchivePathRemap[] = {
    { ".fnt", ".dbf" },
    { ".tbd", ".dsd" },
    { ".tbl", ".dst" },
    { ".ico", ".dbi" },
    { ".xml", ".dbx" },
    { ".mih", ".dmh" },
    { ".var", ".dv" },
    { 0, 0 }
};

int DVDGetDriveStatus();
int OSSuspendThread(void*);
int OSResumeThread(void*);
void VIWaitForRetrace();
TextureAnim* CreateTextureAnim(TextureAnim*, TextureSet*, TextureAnimFile*, int, int) asm("TextureAnim__Init");
int AnimationFrame_LoadingScreen(AnimPlayer*) asm("AnimPlayer__GetFrame");
}

LoadingScreen::LoadingScreen() {
    gLoadingSceneReady = 0;
    gLoadingScreenOn = 0;
    if (!gLoadingThreadStack) {
        Heap__SetNextAlign(32);
        gLoadingThreadStack = new char[kThreadStackSize];
        MemDebugStub(gLoadingThreadStack);
    }
}

LoadingScreen::~LoadingScreen() {}

// Starts the drawing thread, which waits for the first message.
extern "C" void LoadingScreen__StartThread(LoadingScreen*) {
    OSCreateThread(gLoadingThread, (void*)LoadingScreen__ThreadMain, 0, gLoadingThreadStack + kThreadStackSize, kThreadStackSize, kThreadPriority, 1);
    OSInitMessageQueue(gLoadingStartQueue, gLoadingStartMessages, 2);
    OSInitMessageQueue(gLoadingStopQueue, gLoadingStopMessages, 2);
    OSInitMessageQueue(gLoadingStoppedQueue, gLoadingStopMessages, 2);      // the same buffer as the queue above
    OSResumeThread(gLoadingThread);
}

static inline void SetTranslation_LoadingScreen(Mtx44& mtx, const Vec3f& pos) {
    mtx.m[0][0] = 1.0f; mtx.m[0][1] = 0.0f; mtx.m[0][2] = 0.0f; mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = 0.0f; mtx.m[1][1] = 1.0f; mtx.m[1][2] = 0.0f; mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = 0.0f; mtx.m[2][1] = 0.0f; mtx.m[2][2] = 1.0f; mtx.m[2][3] = 0.0f;
    mtx.m[3][3] = 1.0f;
    mtx.SetPos(pos);
}

// Creates Tak at the left end of the path, with the model of a database.
void LoadingScreen__CreateTak(LoadingScreen*, void* database) {
    Instance__Initialize(&gLoadingTak, 0, 0);
    ModelRef ref;
    Database__ResolveRootObject(&ref, (DatabaseFile*)database, 0);
    ts_Actor* tak = &gLoadingTak;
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
    tak->mixer = (AnimMixer*)AnimMixer__Create(1, tak->skeleton);
    AnimationTable__Load("players\\dave\\dave.mdb", tak, 0);
    gLoadingTakPos.x = -2.2f;
    gLoadingTakPos.y = 0.0f;
    gLoadingTakPos.z = 0.0f;
    gLoadingTakFromRight = Rand__IntInclusive(&gRandomSeed, 100) <= 49;
    SetTranslation_LoadingScreen(tak->mtx, gLoadingTakPos);
}

// Frees what LoadingScreen__CreateTak created.
void LoadingScreen__DestroyTak(LoadingScreen*) {
    RenderInstance__FreeSkeleton(&gLoadingTak);
    if (gLoadingTak.mixer) {
        AnimMixer__Destroy(gLoadingTak.mixer);
        gLoadingTak.mixer = 0;
    }
    if (gLoadingTak.textureAnim) {
        TextureAnim__dtor(gLoadingTak.textureAnim, 3);
        gLoadingTak.textureAnim = 0;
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
        OSReceiveMessage(gLoadingStartQueue, &message, 1);
        DiscMessage_LoadingScreen* box = new DiscMessage_LoadingScreen;
        box->background.SetTexture(((Font*)DefaultFont__Get())->textures, kNoImage, 0, 1, 1);
        box->background.SetCornerColor(0, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetCornerColor(1, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetCornerColor(2, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetCornerColor(3, 0.0f, 0.0f, 0.0f, 0.35f);
        box->background.SetPos(0.0f, 0.0f);
        box->background.SetWidth((float)gDisplay.width);
        box->background.SetHeight((float)gDisplay.height);
        box->background.SetLayer(0x8064);
        box->text.Reset();
        gDiscMessage = box;
        box->text.SetPivot(0.5f, 0.5f);
        gDiscMessage->text.SetScreenPos(0.5f, 0.5f);
        gDiscMessage->text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        gDiscMessage->text.ClearText();
        gDiscMessage->text.SetWrapWidth(512.0f);
        gDiscMessage->background.Hide();
        gDiscMessage->background.Draw();
        gDiscMessageDelay = 10;
        gDiscMessageShown = 0;
        do {
            int error = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
            if (!error) {
                gDiscMessage->background.Hide();
                gDiscMessageShown = error;
            } else if (!gDiscMessageDelay) {
                gDiscMessage->text.SetText(GetDiscErrorText(error));
                gDiscMessage->background.Show();
                gDiscMessageShown = 1;
            }
            StepToZero(gDiscMessageDelay, 1);
            Database__SaveQuery();
            LoadingScreen__DrawFrame();
        } while (!OSReceiveMessage(gLoadingStopQueue, &message, 0));
        delete gDiscMessage;
        OSSendMessage(gLoadingStoppedQueue, message, 0);
    }
}

// Hook at the end of a frame: gives the database lookup back its state, which the drawing thread saved.
int LoadingScreen__EndFrameHook() {
    Database__RestoreQuery();
    return 1;
}

// Loads the archive DBUS\NAME.dbu of a level and waits for it. When there is one, only files that are loaded are
// used from then on, and names are changed as kArchivePathRemap says.
extern "C" void* LoadingScreen__LoadLevelArchive(LoadingScreen*, const char* name) {
    char path[0x68];
    int size, data;
    int result[2];
    sprintf(path, "DBUS/%s.dbu", name);
    void* file = UberFile__OpenAsync(path, (GP(void)*)&size, &data);
    while (FileHandle__WaitForCompletion((FileHandle*)file, 0, 0, 0, result) != 1) {}
    FileHandle__Close((FileHandle*)file, 0);
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileCompact);
    DBFileMgr__SetFlags(kDbFileShrink);
    DBFileMgr__SetFlags(kDbFileKeepAlignment);
    void* database = Database__LoadFromMemory(path, (char*)size, data, 0, 0, 0);
    DBFileMgr__PopFlags();
    if (!database) {
        gPathRemaps = 0;
    } else {
        DBFileMgr__SetFlags(kDbFileLoadedOnly);
        gPathRemaps = kArchivePathRemap;
    }
    return database;
}

// Loads the model of Tak or of the animal that he has become (SpiritAnimal).
void* LoadingScreen__LoadGuiseModel(LoadingScreen*, int guise) {
    gGame->guise = guise;
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileShrink);
    void* database;
    switch (guise) {
    case SPIRIT_NONE:
    default: database = (void*)dblLoad("players\\dave\\dave.dbl", 0, 0); break;
    case SPIRIT_JAGUAR: database = (void*)dblLoad("players\\dave\\TakCat.dbl", 0, 0); break;
    case SPIRIT_DRAGON: database = (void*)dblLoad("players\\dave\\TakDragon.dbl", 0, 0); break;
    case SPIRIT_PIRANHA: database = (void*)dblLoad("players\\dave\\TakPiranha.dbl", 0, 0); break;
    case SPIRIT_EAGLE: database = (void*)dblLoad("players\\dave\\TakEagle.dbl", 0, 0); break;
    }
    DBFileMgr__PopFlags();
    gGame->guiseData = database;
    return database;
}

// Loads the model of a character of the mini games.
void* LoadingScreen__LoadCharacterModel(LoadingScreen*, int character) {
    char name[0x100];
    sprintf(name, "players\\dave\\%s.dbl", gPlayerModelNames[character]);
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(kDbFileShrink);
    void* database = (void*)dblLoad(name, 0, 0);
    DBFileMgr__PopFlags();
    return database;
}

// Starts the loading screen for a level that is expected to load in loadTime seconds, and loads the models of the players.
extern "C" void LoadingScreen__Begin(LoadingScreen* self, float loadTime) {
    gLoadingSceneReady = 0;
    gLoadTime = loadTime * 0.8f;
    gLoadingScreenOn = 1;
    gLoadingTextures = (S32)dblLoad("fluff\\Loading.dbl", 0, 0);
    EffectHandle__SelectTextureSet(gLoadingTextures);
    static Vec3f barCorners[4] = {
        Vec3f(0.3f, 0.73f, 0.0f), Vec3f(0.7f, 0.73f, 0.0f), Vec3f(0.7f, 0.93f, 0.0f), Vec3f(0.3f, 0.93f, 0.0f)
    };
    gProgressCorners = *(Quad*)barCorners;
    gLoadingQuads.unk_0 = EffectHandle__Create(0, kLoadingSprites, 1, 0x38, barCorners, 0, 0, -1);
    gLoadingQuads.unk_8 = EffectHandle__Create(1, kLoadingSprites, 3, 0x38, barCorners, 0, 0, -1);

    gLoadingEye.Set(0.0f, 0.5f, 2.2f);
    gLoadingTarget.Set(0.0f, 0.5f, 0.0f);
    Matrix__LookAt(&gLoadingEye, &gLoadingTarget, &kUpVector, &gLoadingCamera);
    SceneMgr__UseReservedBuckets(1);
    gLoadingScene = SceneMgr__CreateScene(&gLoadingCamera, kSceneScreen, 0);
    SceneNode__Init((SceneNode*)&gLoadingSceneRoot);
    gLoadingSceneRoot.flags |= 0x40000000;
    SceneMgr__SetSceneTree((SceneNode*)&gLoadingSceneRoot, 0, 0);
    View* view = &((Scene*)SceneMgr__GetScene(gLoadingScene))->view;
    view->clearColor = Fade__GetColor(0);
    View__SetClearColorEnable(&((Scene*)SceneMgr__GetScene(gLoadingScene))->view, 1);
    SceneMgr__SetSceneEnabled(gLoadingScene, 1);
    SceneMgr__SetSceneLocked(gLoadingScene, 1);
    ShadowMgr__Disable();
    CGfxContext__Reset(gGfxContext, 0xF);
    FrameHook__Set(kFrameHook_AfterSprites, (void (*)(void*))LoadingScreen__EndFrameHook, self);
    void* message = 0;
    gTime.SetMode(Clock::kNormal);
    gLastFrameTime = Timer__GetMilliseconds();
    gLoadingTime = 0.0f;
    OSSendMessage(gLoadingStartQueue, message, 0);

    GameSetup* setup = &gGame->setup;
    void* model;
    if (!setup->characters[0]) model = LoadingScreen__LoadGuiseModel(self, CPersistentData__GetInt(&gGame->persistentData, "takanimal"));
    else model = LoadingScreen__LoadCharacterModel(self, setup->characters[0]);
    LoadingScreen__CreateTak(self, model);
    gLoadingFootLeftId = 0xFF;
    gLoadingFootRightId = 0xFF;
    gLoadingNeck = 0;
    gLoadingFootLeft = 0;
    gLoadingFootRight = 0;
    gLoadingHandLeft = 0;
    gLoadingHandRight = 0;
    Bone__ResetHierarchyAndUpdate(gLoadingTak.skeleton->bones);
    gLoadingHeadScale = 1.0f;
    gLoadTime = loadTime;
    gLoadingTakT = 0.0f;
    gLoadingTakSpeed = 1.0f / loadTime;
    gLoadingTakNormalSpeed = 1.0f / loadTime;
    AnimScript__StartAnimation(&gLoadingTak, kNormalAnimation, 0, kAnimKeepFrame, -1);
    AnimMixer__Update(gLoadingTak.mixer, 1, 1);
    gNextStepFrame = kRightFootFrame;
    gLoadingNormalAnimation = 1;
    gLoadingSlowMotion = 0;
    gStepsDone = 0;
    gLastAnimationFrame = 0;

    gStarsEmitter = (void*)ParticleEmitter__Create("LoadBGStars", &kZeroVector, 0, 0, 0, 0, 1, 0, -1);
    if (gStarsEmitter) Emitter__SetAlwaysActive((unsigned)gStarsEmitter);
    gSparksEmitter1 = (void*)ParticleEmitter__Create("barrelexp_sparktrail", &gSparksPos1, 0, 0, 0, 0, 0, 0, -1);
    if (gSparksEmitter1) {
        Emitter__Deactivate((U32)gSparksEmitter1);
        Emitter__SetAlwaysActive((unsigned)gSparksEmitter1);
    }
    gSparksEmitter2 = (void*)ParticleEmitter__Create("barrelexp_sparktrail", &gSparksPos2, 0, 0, 0, 0, 0, 0, -1);
    if (gSparksEmitter2) {
        Emitter__Deactivate((U32)gSparksEmitter2);
        Emitter__SetAlwaysActive((unsigned)gSparksEmitter2);
    }
    gSparksT = 0.0f;
    gSparksOn = 0;
    lbl_804063E0 = 0;
    gBallEmitter = (void*)ParticleEmitter__Create("LoadBall", &gBallPos, 0, 0, 0, 0, 0, 0, -1);
    if (gBallEmitter) Emitter__SetAlwaysActive((unsigned)gBallEmitter);

    // The ball starts ahead of him.
    gBallPitch = (Rand__FloatMax(&gRandomSeed, 10.0f) + 70.0f) * kDegToRad;
    gBallYaw = kDegToRad * 60.0f;
    if (gLoadingTakFromRight) gBallYaw = -gBallYaw;
    Mat33 turn;
    turn.SetRotX(gBallPitch);
    turn.RotateY(gBallYaw);
    gBallPos = kUpVector * turn;
    gBallPos *= 1.2f;
    gBallPos += gLoadingTakPos;
    gBallPos.y += 0.5f;

    ParticleMgr__SetSuspended(1);
    F32 ambient[3] = { 0.2f, 0.2f, 0.2f };
    SceneLights__SetAmbientColor((Vec3f*)ambient);
    HwLight light;
    light.flags = kHwLight_On | kHwLight_Directional;
    light.pos.Set(0.0f, 1.0f, 0.0f);
    light.color.x = 0.5f;
    light.color.y = 0.8f;
    light.color.z = 0.7f;
    gBallLight = SceneLights__AddLight(&light);
    light.color.x = 0.6f;
    light.color.y = 0.6f;
    light.color.z = 0.4f;
    gCounterLight = SceneLights__AddLight(&light);
    gLoadingSceneRoot.instance = &gLoadingTak;
    gLoadingSceneReady = 1;
    gLoadingSceneRoot.flags &= ~0x40000000;
    if (setup->numPlayers == 2) LoadingScreen__LoadCharacterModel(self, setup->characters[1]);
}

// Ends the loading screen: fades it out, waits until the drawing thread has stopped, and frees everything.
extern "C" void LoadingScreen__End(LoadingScreen* self) {
    OSSuspendThread(gLoadingThread);
    LoadingQuads* quads = &gLoadingQuads;
    if (quads->progress) {
        EffectHandle__Release((int)quads->progress);
        quads->progress = 0;
    }
    Fade__StartOutPreset(0, 0, 0);
    Fade__UpdateAll();
    OSResumeThread(gLoadingThread);
    while (Fade__IsActive(0)) VIWaitForRetrace();
    void* message = 0;
    OSSendMessage(gLoadingStopQueue, 0, 1);
    OSReceiveMessage(gLoadingStoppedQueue, &message, 1);
    CGfxContext__Reset(gGfxContext, 0xF);
    FrameHook__Clear(kFrameHook_AfterSprites);
    // The bones get their normal size back.
    Bone__SetScale(gLoadingNeck, 1.0f);
    Bone__SetScale(gLoadingFootLeft, 1.0f);
    Bone__SetScale(gLoadingFootRight, 1.0f);
    Bone__SetScale(gLoadingHandLeft, 1.0f);
    Bone__SetScale(gLoadingHandRight, 1.0f);
    EffectHandle__ReleaseGroup(kLoadingSprites);
    EffectHandle__ForgetTextureSetOf(gLoadingTextures);
    ShadowMgr__Enable();
    if (gBallEmitter) ParticleEmitter__Kill((U32)gBallEmitter);
    gBallEmitter = 0;
    if (gStarsEmitter) ParticleEmitter__Kill((U32)gStarsEmitter);
    gStarsEmitter = 0;
    if (gSparksEmitter1) ParticleEmitter__Kill((U32)gSparksEmitter1);
    gSparksEmitter1 = 0;
    if (gSparksEmitter2) ParticleEmitter__Kill((U32)gSparksEmitter2);
    gSparksEmitter2 = 0;
    if (gUnusedLoadingEmitter) ParticleEmitter__Kill((U32)gUnusedLoadingEmitter);
    gUnusedLoadingEmitter = 0;
    ParticleMgr__SetSuspended(0);
    SceneMgr__DestroyScene(gLoadingScene);
    SceneMgr__UseReservedBuckets(0);
    SceneLights__Reset();
    LoadingScreen__DestroyTak(self);
    gLoadingScreenOn = 0;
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
    if (OSGetCurrentThread() != gLoadingThread) return;
    CInputMgr* input = gInput;
    input->BeginFrame();
    input->EndFrame();
    float dt = 0.0f;
    if (gLoadingSceneReady) {
        if (!gDiscMessageShown) {
            dt = (Timer__GetMilliseconds() - gLastFrameTime) * 0.001f;
            gTime.Tick();
            gLoadingTime += dt;
        }
        if (!gLoadingNeck) {
            Skeleton__FindBoneByName(gLoadingTak.skeleton, &gLoadingNeck, "neck");
            Skeleton__FindBoneByName(gLoadingTak.skeleton, &gLoadingFootLeft, "footleft");
            Skeleton__FindBoneByName(gLoadingTak.skeleton, &gLoadingFootRight, "footright");
            Skeleton__FindBoneByName(gLoadingTak.skeleton, &gLoadingHandLeft, "handleft");
            Skeleton__FindBoneByName(gLoadingTak.skeleton, &gLoadingHandRight, "handright");
            Skeleton__FindBoneIdByName(gLoadingTak.skeleton, &gLoadingFootLeftId, "footleft");
            Skeleton__FindBoneIdByName(gLoadingTak.skeleton, &gLoadingFootRightId, "footright");
        }

        // Tak's way along the path
        if (gLoadingSlowMotion) {
            if (gLoadingNormalAnimation) gLoadingTakSpeed = 0.1f;
            else gLoadingTakSpeed = 0.05f;
        } else {
            gLoadingTakSpeed = gLoadingTakNormalSpeed;
        }
        gLoadingTakT += gLoadingTakSpeed * dt;
        gLoadingTakT = Min(1.0f, gLoadingTakT);
        gLoadingTakPos = LoadingScreen__PathPoint(gLoadingTakT);
        Vec3f ahead = LoadingScreen__PathPoint(gLoadingTakT + 0.01f);
        Vec3f way = ahead - gLoadingTakPos;
        float pitch = Atan2(-way.y, LenXZ(way));
        float yaw = Atan2(way.x, way.z);
        gLoadingTakPos.z *= 0.3f;

        // Grass flies up where a foot touches the ground.
        int frame = AnimationFrame_LoadingScreen(&gLoadingTak.players[0]);
        Vec3f center;
        if (gStepsDone) {
            if (frame < gLastAnimationFrame) gStepsDone = 0;
        } else if (frame >= gNextStepFrame) {
            int foot;
            if (gNextStepFrame == kRightFootFrame) {
                gNextStepFrame = kLeftFootFrame;
                foot = gLoadingFootRightId;
            } else {
                gNextStepFrame = kRightFootFrame;
                gStepsDone = 1;
                foot = gLoadingFootLeftId;
            }
            Skeleton__GetBoneModelStart(gLoadingTak.skeleton, foot, &center);
            center += gLoadingTakPos;
            center.y -= 0.14f;
            ParticleMgr__SetSuspended(0);
            ParticleEffect__Spawn("foot_grass", &center, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            ParticleMgr__SetSuspended(1);
        }
        gLastAnimationFrame = frame;

        gLoadingTak.mtx.SetRotX(pitch);
        gLoadingTak.mtx.RotateY(yaw);
        gLoadingTak.mtx.SetPos(gLoadingTakPos);
        if (gLoadingTakPos.x < -2.6000001f) gLoadingTakPos.x = -2.6000001f;
        if (gLoadingTakPos.x > 2.6000001f) gLoadingTakPos.x = 2.6000001f;
        center = gLoadingTakPos;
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
        { float speed = -stickY * 1.2f; gBallPitch += dt * speed; }
        if (gBallPitch < 0.0f) gBallPitch = 0.0f;
        else if (gBallPitch > kPI) gBallPitch = kPI;
        { float speed = stickX * 1.2f; gBallYaw += dt * speed; }
        float sway = kDegToRad * 5.0f;
        sway *= cosf(gLoadingTime * 2.0f);
        Mat33 turn;
        turn.SetRotX(gBallPitch + sway);
        turn.RotateY(gBallYaw + sway);
        gBallPos = kUpVector * turn;
        gBallPos *= 1.2f;
        gBallPos += center;

        // Sizes of the head, the feet and the hands
        gLoadingHeadScale += dt * cStickY;
        if (gLoadingHeadScale < 0.7f) gLoadingHeadScale = 0.7f;
        else if (gLoadingHeadScale > 1.5f) gLoadingHeadScale = 1.5f;
        Bone__SetScale(gLoadingNeck, gLoadingHeadScale);
        gLoadingFootScale += dt * cStickX;
        if (gLoadingFootScale >= 1.0f) {
            if (gLoadingFootScale > 1.6f) gLoadingFootScale = 1.6f;
        } else {
            gLoadingFootScale = 1.0f;
        }
        Bone__SetScale(gLoadingFootLeft, gLoadingFootScale);
        Bone__SetScale(gLoadingFootRight, gLoadingFootScale);
        if (growHands) gLoadingHandScale += dt;
        else if (shrinkHands) gLoadingHandScale -= dt;
        if (gLoadingHandScale > 1.4f) gLoadingHandScale = 1.4f;
        if (gLoadingHandScale < 0.8f) gLoadingHandScale = 0.8f;
        Bone__SetScale(gLoadingHandLeft, gLoadingHandScale);
        Bone__SetScale(gLoadingHandRight, gLoadingHandScale);

        // The trails take two seconds for the path.
        if (sparks) {
            gSparksT += dt * 0.5f;
            if (gSparksT >= 1.0f) {
                gSparksT = 0.0f;
                gSparksOn = 0;
            }
            gSparksPos1 = LoadingScreen__PathPoint(gSparksT);
            gSparksPos2 = gSparksPos1;
            gSparksPos1.y += 0.1f;
            gSparksPos1.z -= 0.3f;
            gSparksPos2.y -= 0.1f;
            gSparksPos2.z += 0.3f;
            if (!gSparksOn) {
                if (gSparksEmitter1) Emitter__Activate((U32)gSparksEmitter1);
                if (gSparksEmitter2) Emitter__Activate((U32)gSparksEmitter2);
                gSparksOn = 1;
            }
        } else if (gSparksOn) {
            if (gSparksEmitter1) Emitter__Deactivate((U32)gSparksEmitter1);
            if (gSparksEmitter2) Emitter__Deactivate((U32)gSparksEmitter2);
            gSparksOn = 0;
        }

        int normal = other ^ 1;
        bool isNormal = normal != 0;
        if ((gLoadingNormalAnimation && !isNormal) || (!gLoadingNormalAnimation && isNormal)) {
            AnimScript__StartAnimation(&gLoadingTak, normal ? kNormalAnimation : kOtherAnimation, frame, kAnimKeepFrame | 0x80, -1);
            gLoadingNormalAnimation = normal;
        }
        gLoadingSlowMotion = slow;
        S16 ticks = (S16)(dt * 300.0f + 0.5f);
        if (slow) ticks = (S16)(dt * 75.0f + 0.5f);
        AnimMixer__Update(gLoadingTak.mixer, ticks, 1);

        // The ball lights him, and a second light comes from the opposite side.
        Vec3f toBall = gBallPos - center;
        SceneLights__SetLightPos(gBallLight, &toBall);
        Negate(toBall);
        SceneLights__SetLightPos(gCounterLight, &toBall);
    }
    gLastFrameTime = Timer__GetMilliseconds();
    if (gLoadingQuads.progress) {
        if (gLoadingTime >= gLoadTime) {
            EffectHandle__Release((int)gLoadingQuads.progress);
            gLoadingQuads.progress = 0;
        } else {
            gProgressCorners.corners[3].x = gProgressCorners.corners[0].x = gLoadingTime / gLoadTime * 0.39999998f + 0.3f;
        }
    }
    FrameHook__Set(kFrameHook_AfterScene, (void (*)(void*))LoadingScreen__DrawSpritesHook, 0);
    MenuItem__ClearDrawQueue();
    gDiscMessage->background.Draw();
    MenuItem__DrawQueued();
    ParticleMgr__Update();
    Render__DrawFrame();
    FrameHook__Clear(kFrameHook_AfterScene);
}

// Hook in the middle of a frame: draws only the quads of the loading screen, and leaves the others for the end. In spite of
// their names EffectHandle__HideGroup hides a group and EffectHandle__ShowGroup shows it.
int LoadingScreen__DrawSpritesHook() {
    EffectHandle__ShowGroup(kLoadingSprites);
    EffectHandle__HideGroup(0);
    EffectHandle__DrawAll();
    EffectHandle__HideGroup(kLoadingSprites);
    EffectHandle__ShowGroup(0);
    return 1;
}

// The point t of the path, 0 to 1: a wave from one side of the screen to the other.
Vec3f LoadingScreen__PathPoint(float t) {
    if (gLoadingTakFromRight) t = 1.0f - t;
    float start = kPI * -0.25f;
    float wave = sinf(t * (kPI * 2.5f - start) + start);
    Vec3f point(t * 4.4f + -2.2f, wave * 0.15f + 0.2f, wave * 0.3f);
    return point;
}
