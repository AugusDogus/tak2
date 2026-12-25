// The cutscene player: reads the tokens of a compiled cutscene script, starts, runs and ends a cutscene.
#include "game/functions.h"
#include "game/actor.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/cutscene.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/light.h"
#include "game/path.h"
#include "game/sound.h"
#include "game/world.h"


extern "C" {
extern DatabaseTable* gKeyCurveTables[10]; // tables of key curves
extern S32 gNumKeyCurveTables;                // number of tables
extern Color kCinemaBarColor;              // of the bars, black
extern S32 kCutsceneFadeColor;                // white
extern S32 gLevelLoading;                // set while a level or a cutscene is loaded, never read
extern const char* kRememberedCutscenes[];      // cutscenes that the save game remembers, "" at the end
extern Vec3f kZeroVector;              // zero
// Static locals of CutscenePlayer__AddBars and their guards
extern Vec3f gBottomBarCorners[4], gTopBarCorners[4];
extern S32 gBottomBarCornersReady, gTopBarCornersReady;

int ActivateEmitter(int id) asm("Emitter__Activate");
int DeactivateEmitter(int id) asm("Emitter__Deactivate");
}

// Adds a curve to the command, or replaces the one of the same type.
extern "C" int CutsceneCommand__ReadCurve(CutsceneCommand* self)
{
    int type = CutsceneCommand__ReadCurveType(self);
    if (!type) return 0;
    if (!ReadToken(self, kToken_Curve)) return 0;
    const char* curve = 0;
    int j;
    for (j = 0; j < gNumKeyCurveTables; j++) {
        DatabaseTable* table = gKeyCurveTables[j];
        int i;
        for (i = 0; i < table->count; i++) {
            curve = (const char*)dblGetItem(table, i);
            if (!strcasecmp(self->stringValue, curve)) break;      // a KeyCurve starts with its name
            curve = 0;
        }
        if (i < table->count) break;
    }
    if (!curve) return 0;
    int found = 0x7FFFFFFF;
    for (j = 0; j < self->numTracks; j++) {
        if (type == self->tracks[j].channel) {
            found = j;
            break;
        }
    }
    int n = self->numTracks;
    if (found < n) {
        KeyCurveReader__Start(&self->tracks[found].reader, (KeyCurve*)curve);
        return 1;
    }
    if (n >= self->maxTracks) return 0;
    KeyCurveReader__Start(&self->tracks[n].reader, (KeyCurve*)curve);
    self->tracks[self->numTracks].channel = type;
    int count = ++self->numTracks;
    if (self->type == kCommand_Camera && (self->player->flags & CUTSCENE_CAMERA_FROM_VIEW))
        CutsceneCommand__JoinCurveToGameCamera(self, &self->tracks[count - 1], 1);
    return 1;
}

// Reads the position.
extern "C" int CutsceneCommand__ReadPosition(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_X)) return 0;
    self->pos.x = self->floatValue;
    Vec3f& pos = self->pos;
    if (!ReadToken(self, kToken_Y)) return 0;
    pos.y = self->floatValue;
    if (!ReadToken(self, kToken_Z)) return 0;
    pos.z = self->floatValue;
    self->flags |= kCommandFlag_HasPosition;
    return 1;
}

// Reads the rotation, a quaternion or angles.
extern "C" int CutsceneCommand__ReadRotation(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_X)) return 0;
    self->rot.x = self->floatValue;
    Quat& rot = self->rot;
    if (!ReadToken(self, kToken_Y)) return 0;
    rot.y = self->floatValue;
    if (!ReadToken(self, kToken_Z)) return 0;
    rot.z = self->floatValue;
    if (!ReadToken(self, kToken_W)) return 0;
    rot.w = self->floatValue;
    self->flags |= kCommandFlag_HasRotation;
    return 1;
}

// Reads the scale.
extern "C" int CutsceneCommand__ReadScale(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_X)) return 0;
    self->scale.x = self->floatValue;
    Vec3f& scale = self->scale;
    if (!ReadToken(self, kToken_Y)) return 0;
    scale.y = self->floatValue;
    if (!ReadToken(self, kToken_Z)) return 0;
    scale.z = self->floatValue;
    return 1;
}

// Reads the colour.
extern "C" int CutsceneCommand__ReadColor(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_Red)) return 0;
    self->color.x = self->floatValue;
    if (!ReadToken(self, kToken_Green)) return 0;
    self->color.y = self->floatValue;
    if (!ReadToken(self, kToken_Blue)) return 0;
    self->color.z = self->floatValue;
    return 1;
}

// Hides or shows what the command controls, and its children. Hiding an ActorLink detaches the actor.
extern "C" int CutsceneCommand__SetHidden(CutsceneCommand* self, int hide)
{
    switch (self->type) {
    case kCommand_Actor:
        self->actor->Hide(hide);
        if (IsType(self->actor, kClass_Simple)) CSimple__HideShadow((CSimple*)self->actor, hide);
        break;
    case kCommand_Instance:
        if (hide) Instance__Hide_80275DE0(self->instance);
        else Instance__Show_80275DD0(self->instance);
        break;
    case kCommand_ParticleEmitter:
        if (hide) DeactivateEmitter((U32)self->handle);
        else ActivateEmitter((U32)self->handle);
        break;
    case kCommand_ActorLink:
        if (self->linkParent) {
            if (hide) CutsceneCommand__LinkToBone(self->linkChild, 0, 0xFF, &kZeroVector);
            else CutsceneCommand__LinkToBone(self->linkChild, self->linkParent, self->linkBone, &self->linkOffset);
        }
        break;
    }
    if (hide) self->flags &= ~kCommandFlag_Shown;
    else self->flags |= kCommandFlag_Shown;
    for (CutsceneCommand* c = self->player->commands; c; c = c->next)
        if (c->parent == self) CutsceneCommand__SetHidden(c, hide);
}

// The words of a script are little-endian.
static inline void ReadInt(CutsceneCommand* self, S32& value)
{
    int a = *self->scriptInts;
    self->scriptInts++;
    int b;
    U8* s = (U8*)&a;
    U8* d = (U8*)&b;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    value = b;
}
static inline void ReadFloat(CutsceneCommand* self, F32& value)
{
    float a = *self->scriptFloats;
    self->scriptFloats++;
    float b;
    U8* s = (U8*)&a;
    U8* d = (U8*)&b;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    value = b;
}

// Reads the next token and its value; a string is padded to 4 bytes. 0 for an unknown token.
extern "C" int CutsceneCommand__NextToken(CutsceneCommand* self, int)
{
    ReadInt(self, self->token);
    int i;
    for (i = 0; i < kNumCutsceneTokens; i++)
        if (kCutsceneTokens[i].token == self->token) break;
    if (i == kNumCutsceneTokens) return 0;
    strcpy(self->tokenName, kCutsceneTokens[i].name);
    int type = kCutsceneTokens[i].type;
    switch (type) {
    case kTokenValue_Int:
        self->valueType = type;
        ReadInt(self, self->intValue);
        break;
    case kTokenValue_Float:
        self->valueType = type;
        ReadFloat(self, self->floatValue);
        break;
    case kTokenValue_String:
        self->valueType = type;
        strcpy(self->stringValue, self->script);
        self->script += (strlen(self->stringValue) + 4) & ~3;
        break;
    default:
        return 0;
    }
    return 1;
}

// Skips to the label of that name, 0 if it is not in the rest of the script.
extern "C" int CutsceneCommand__SeekLabel(CutsceneCommand* self, const char* name)
{
    char label[100];
    strcpy(label, name);
    do {
        if (!CutsceneCommand__NextToken(self, 1)) return 0;
    } while (self->token != kToken_Label || strcasecmp(label, self->stringValue));
    return 1;
}

// Name of a token, null if it is unknown.
extern "C" const char* CutsceneCommand__GetTokenName(CutsceneCommand*, int token)
{
    int i;
    for (i = 0; i < kNumCutsceneTokens; i++)
        if (token == kCutsceneTokens[i].token) break;
    if (i == kNumCutsceneTokens) return 0;
    return kCutsceneTokens[i].name;
}

// Reads the type of the next event.
extern "C" int CutsceneCommand__ReadEventType(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_EventType)) return 0;
    self->event = self->intValue;
    return 1;
}

// Reads CutsceneCurve::type, 0 if it is missing.
extern "C" int CutsceneCommand__ReadCurveType(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_CurveType)) return 0;
    return self->intValue;
}

// Covers a scene with a colour. The flags are those of a "FadeDuringCutScene" command.
extern "C" void Scene__SetFadeColor(Scene* scene, Vec4f color, U32 flags)
{
    int mode = 0;
    switch (flags & kCommandFlag_FadeBlendMask) {
    case 0:
        break;
    case kCommandFlag_FadeBlend1:
        mode = 1;
        break;
    case kCommandFlag_FadeBlend2:
        mode = 2;
        break;
    case kCommandFlag_FadeBlendMask:
        mode = 3;
        break;
    }
    if (flags & kCommandFlag_FadeUnderBucket) mode |= 0x10;
    if (!(flags & kCommandFlag_FadeBeforeParticles)) mode |= 0x20;
    Vec4f c = color;
    Scene__SetOverlay(scene, (Vec4f*)&c, mode);
}

// Collects the key curves of all loaded databases.
extern "C" void Cutscene__CollectKeyCurves()
{
    gNumKeyCurveTables = 0;
    for (void* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject())
        for (void* table = Database__FindRecord(file, kChunkKeyCurves, 0, 0, 0, 0, 0, 0); table; table = Database__NextRecord())
            gKeyCurveTables[gNumKeyCurveTables++] = (DatabaseTable*)table;
}

CutscenePlayer::CutscenePlayer()
{
    uberFile = 0;
    fileData = 0;
    script = 0;
    databases[0] = 0;
    databases[1] = 0;
    databases[2] = 0;
    commands = 0;
    bottomBar = 0;
    topBar = 0;
    flags = 0;
    pauseFrames = 0;
    CutsceneCommand** record = free;
    for (int i = kNumCommands; i; i--) {
        CutsceneCommand* c = new CutsceneCommand;
        *record++ = c;
        CutsceneCommand__InitPooled(c);
    }
}

// Frees the cutscene and undoes its global effects; full: also the command records. Returns whether one was loaded.
extern "C" int CutscenePlayer__Unload(CutscenePlayer* self, int full)
{
    bool wasLoaded = true;
    if (!self->script) wasLoaded = false;
    self->flags &= ~CUTSCENE_RUNNING;
    if (self->databases[0]) Database__UnloadFile((DatabaseFile*)self->databases[0], 0);
    if (self->databases[1]) Database__UnloadFile((DatabaseFile*)self->databases[1], 0);
    if (self->databases[2]) Database__UnloadFile((DatabaseFile*)self->databases[2], 0);
    if (self->fileData) MemFree(self->fileData);
    self->script = 0;
    self->databases[0] = 0;
    self->databases[1] = 0;
    self->databases[2] = 0;
    self->fileData = 0;
    gCutsceneFile = 0;
    CutscenePlayer__FreeCommands(self);
    if (full) {
        CutsceneCommand** records = self->free;
        for (int i = 0; i < CutscenePlayer::kNumCommands; i++) {
            delete records[i];
            records[i] = 0;
        }
    }
    gTime.maxDelta = 100;
    if (self->flags & CUTSCENE_AMBIENT_CHANGED) SceneLights__RestoreAmbientColor();
    if (self->flags & CUTSCENE_LIGHTS_REPLACED) SceneLights__ResumeDirectionalLights();
    if (self->flags & CUTSCENE_LIGHTS_WERE_ON) gLightMgr.enabled = 1;
    U32 flags = self->flags;
    self->flags = flags & ~(CUTSCENE_AMBIENT_CHANGED | CUTSCENE_LIGHTS_REPLACED | CUTSCENE_LIGHTS_WERE_ON);
    if (!(flags & CUTSCENE_NO_BARS)) CutscenePlayer__RemoveBars(self);
    SceneMgr__SetPartitionMode(0);
    self->flags &= ~(CUTSCENE_WAITS_FOR_SOUND | CUTSCENE_STARTED);
    return wasLoaded;
}

// Frees the commands.
extern "C" void CutscenePlayer__FreeCommands(CutscenePlayer* self)
{
    while (self->commands) {
        CutsceneCommand* c = self->commands;
        CutsceneCommand* next = c->next;
        CutscenePlayer__FreeCommand(self, c);
        self->commands = next;
    }
    self->commands = 0;
}

static inline bool HasFlag(CutsceneCommand* c, U32 flag)
{
    bool on = true;
    if (!(c->flags & flag)) on = false;
    return on;
}

// Takes one of the command records, or makes a new one when they are in use.
extern "C" CutsceneCommand* CutscenePlayer__AllocCommand(CutscenePlayer* self)
{
    int i;
    for (i = 0; i < CutscenePlayer::kNumCommands; i++)
        if (HasFlag(self->free[i], kCommandFlag_Free)) break;
    if (i != CutscenePlayer::kNumCommands) {
        self->free[i]->flags &= ~kCommandFlag_Free;
        CutsceneCommand__Reset(self->free[i], 0);
        return self->free[i];
    }
    return new CutsceneCommand;
}

// Ends a command and gives its record back.
extern "C" void CutscenePlayer__FreeCommand(CutscenePlayer* self, CutsceneCommand* command)
{
    CutsceneCommand__Release(command);
    if (HasFlag(command, kCommandFlag_Pooled)) command->flags |= kCommandFlag_Free;
    else delete command;
}

static inline void BeginLoading(CutscenePlayer* self, CWorld* world)
{
    self->flags |= CUTSCENE_RUNNING | CUTSCENE_LOADING | CUTSCENE_START_SOUND;
    CWorld__SetPlayerControl(world, 0);
}

// Starts a cutscene of the level. A message is shown when its file is missing.
extern "C" int CutscenePlayer__Play(CutscenePlayer* self, const char* name, int canSkip, int view, int bars)
{
    int wasLoaded = CutscenePlayer__Unload(self, 0);
    self->flags = 0;
    if (canSkip) self->flags = CUTSCENE_CAN_SKIP;
    if (!bars) self->flags |= CUTSCENE_NO_BARS;
    self->view = view;
    self->fadeKind = 0;
    if (wasLoaded) self->flags |= CUTSCENE_REPLACED_OTHER;
    strncpy(self->name, name, sizeof(self->name));
    self->name[sizeof(self->name) - 1] = 0;
    self->flags |= CUTSCENE_SEND_EVENT;
    char path[100];
    if (!strcasecmp(name, "shamanlevel")) {
        strcpy(path, "CutScene\\AnmlTmpl\\PSNewAb.cut");
        self->flags |= CUTSCENE_AT_PLAYER;
    } else {
        sprintf(path, "CutScene\\%s\\%s.cut", CWorld__GetLevelDir(gWorld), name);
    }
    StreamQueue__SetPaused(&gSound->music, 1);
    self->pauseFrames = 30;              // frames until the streams go on
    self->uberFile = UberFile__OpenAsync(path, &self->fileData, (int*)&self->fileSize);
    if (!self->uberFile) {
        char message[100];
        sprintf(message, "Cut scene \"%s\" plays here.", name);
        HintTable__ShowCustom(&gGame->hints, 3.0f, message, 1);
        Debug__ReportMissingFile(path, 1);
        return 0;
    }
    BeginLoading(self, gWorld);
    CWorld* world = gWorld;
    world->inputDisabled = 1;
    world->GetPlayer(0)->invulnerableTime = 10000.0f;
    int i;
    for (i = 0; strcasecmp(name, kRememberedCutscenes[i]) && kRememberedCutscenes[i][0]; i++)
        ;
    if (kRememberedCutscenes[i][0]) CPersistentData__SetInt(&gGame->persistentData, kRememberedCutscenes[i], 1);
    world = gWorld;
    self->animationDelay = 0.0f;
    world->fadeInFrame = 0x7FFFFFFF;
    return 1;
}

// Finishes the start once the file is loaded: saves the camera and the place of the player and reads the script.
// 0 while it loads or if it fails.
extern "C" int CutscenePlayer__FinishLoading(CutscenePlayer* self)
{
    int size;
    if (!FileHandle__WaitForCompletion((FileHandle*)self->uberFile, 0, 0, 0, &size)) return 0;
    self->flags &= ~CUTSCENE_LOADING;
    FileHandle__Close((FileHandle*)self->uberFile, 0);
    self->uberFile = 0;
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(4);
    self->databases[0] = Database__LoadFromMemory("cutscene.cut", (char*)self->fileData, (int)self->fileSize, 0, 0, 0);
    DBFileMgr__PopFlags();
    if (!self->databases[0]) goto fail;
    self->fileData = 0;
    strcpy(self->sound, "");
    if (gLightMgr.IsActive()) self->flags |= CUTSCENE_LIGHTS_WERE_ON;
    if (!(self->flags & (CUTSCENE_KEEP_SAVED_CAMERA | CUTSCENE_REPLACED_OTHER))) {
        self->oldCameraMode = gCameraMgr[self->view].stack.CurrentId();
        self->oldCameraPos = GeneralCamera__GetUp((GeneralCamera*)CameraStack__Find(&gCameraMgr[self->view].GetStack(), kGeneralCam));
        self->oldFov = ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.fov;
        self->oldAspect = ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.aspect;
    }
    {
        CWorld* world = gWorld;
        self->flags &= ~CUTSCENE_KEEP_SAVED_CAMERA;
        self->playerPos = world->GetPlayer(0)->pos;
        self->playerYaw = world->GetPlayer(0)->yaw;
        self->base.SetIdentity();
        if (world->GetPlayer(0)->mode == AVATAR_MODE_ROAM
            && AvatarModeRoam__GetStateId((AvatarModeRoam*)world->GetPlayer(0)->CurrentMode()) == AVATAR_ROAM_FLEA) {
            self->oldCameraMode = kFollowCam;
            self->flags |= CUTSCENE_FOLLOW_CAMERA;
        }
    }
    {
        int scriptSize;     // not used
        self->script = dblFindSection(kChunkCutsceneScript, "1000", (DatabaseFile*)self->databases[0], &scriptSize);
    }
    if (dblFindSection(kChunkAnimations, "1000", (DatabaseFile*)self->databases[0], 0)) gCutsceneFile = (DatabaseFile*)self->databases[0];
    Cutscene__CollectKeyCurves();
    if (self->flags & CUTSCENE_LIKE_LEVEL_LOAD) {
        fn_802752B8(1);
        gLevelLoading = 1;
    }
    if (!CutscenePlayer__ParseScript(self)) {
    fail:
        CutscenePlayer__Stop(self, 1);
        return 0;
    }
    fn_802752B8(0);
    gLevelLoading = 0;
    gTime.maxDelta = 100000;
    if (Fade__IsFadingOut(0) || Fade__IsFadedOut(0)) self->flags |= CUTSCENE_FADE_IN;
    if ((self->flags & CUTSCENE_FADE_IN) && !Fade__IsFadingOut(0) && !Fade__IsFadedOut(0)) {
        CutscenePlayer__FadeOut(self);
        self->flags |= CUTSCENE_FADING_OUT;
    }
    self->time = self->startTime;
    if (!strcasecmp(self->name, "GSJibFrg")) self->time = 2.8f;
    return 1;
}

// Ends the cutscene and gives the camera and the controls back. Without force only one that can be skipped.
extern "C" int CutscenePlayer__Stop(CutscenePlayer* self, int force)
{
    U32 flags = self->flags;
    if (!(flags & CUTSCENE_RUNNING)) return 0;
    if (!(flags & CUTSCENE_CAN_SKIP) && !force) return 0;
    int covered = 0;
    if (Fade__IsFadingOut(0) || Fade__IsFadedOut(0)) covered = 1;
    if (!strcasecmp(self->name, "overfals")) covered = 1;
    StreamQueue__Kill(&gSound->dialog);
    CutscenePlayer__Unload(self, 0);
    if (covered) {
        CWorld* world = gWorld;
        Fade__StartOutPreset(2, 0, 0);
        world->fadeInFrame = world->frame + 3;
    }
    CCameraMgr__EnableShake(&gCameraMgr[self->view], 1);
    if (!(self->flags & CUTSCENE_LEAVE_CAMERA)) CutscenePlayer__RestoreCamera(self);
    CWorld* world = gWorld;
    world->inputDisabled = 0;
    CWorld__SetPlayerControl(world, 1);
    gWorld->GetPlayer(0)->invulnerableTime = 0.0f;
    return 1;
}

static inline int ReadCommand(CutsceneCommand* c, const char* script, const char* scriptEnd, CutsceneCommand* next, CutscenePlayer* self)
{
    return CutsceneCommand__Read(c, script, scriptEnd, next, self, (self->flags >> 3) & 1);
}

// Reads the script: the header, then the commands, whose labels it lists. Then finds the parents.
extern "C" int CutscenePlayer__ParseScript(CutscenePlayer* self)
{
    CutsceneCommand* file = CutscenePlayer__AllocCommand(self);
    ReadCommand(file, self->script, self->scriptEnd, 0, self);
    if (file->type != kCommand_File) return 0;
    if (!ReadToken(file, kToken_Version)) return 0;
    if (file->floatValue != 1.3f) return 0;
    if (!ReadToken(file, kToken_Start)) return 0;
    self->startTime = file->floatValue;
    if (!ReadToken(file, kToken_Length)) return 0;
    self->length = file->floatValue;
    if (self->length <= 0.0f) return 0;
    if (CutsceneCommand__ReadOptionalToken(file, kToken_Settings)) {
        U32 settings = file->intValue;
        self->flags |= settings;
    }
    if (!ReadToken(file, kToken_Count)) return 0;
    self->numCommands = file->intValue;
    for (int i = 0; i < self->numCommands; i++) {
        if (!ReadToken(file, kToken_AtLabel)) return 0;
        const char* cursor = file->script;
        if (!CutsceneCommand__SeekLabel(file, file->stringValue)) return 0;
        CutsceneCommand* c = CutscenePlayer__AllocCommand(self);
        if (ReadCommand(c, file->script, self->scriptEnd, self->commands, self))
            self->commands = c;
        else
            CutscenePlayer__FreeCommand(self, c);
        file->script = cursor;
    }
    CutscenePlayer__FreeCommand(self, file);
    for (CutsceneCommand* c = self->commands; c; c = c->next) {
        int index = c->parentIndex;
        if (index == -1) {
            c->parent = 0;
        } else {
            CutsceneCommand* parent;
            for (parent = self->commands; parent; parent = parent->next)
                if (parent->index == index) break;
            if (parent) c->parent = parent;
        }
    }
    return 1;
}

// Shows the black bars over 5% of the screen at each edge.
extern "C" void CutscenePlayer__AddBars(CutscenePlayer* self)
{
    if (self->bottomBar) return;
    if (!gBottomBarCornersReady) {
        Vec3f* corner = gBottomBarCorners;
        corner->Set(0.0f, 0.0f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.0f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.05f, 0.0f);
        corner++;
        corner->Set(0.0f, 0.05f, 0.0f);
        gBottomBarCornersReady = 1;
    }
    if (!gTopBarCornersReady) {
        Vec3f* corner = gTopBarCorners;
        corner->Set(0.0f, 0.95f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.95f, 0.0f);
        corner++;
        corner->Set(1.0f, 1.0f, 0.0f);
        corner++;
        corner->Set(0.0f, 1.0f, 0.0f);
        gTopBarCornersReady = 1;
    }
    self->bottomBar = (void*)EffectHandle__Create(kNoImage, 0, 0xFFFF, 0x20, gBottomBarCorners, 0, &kCinemaBarColor, -1);
    self->topBar = (void*)EffectHandle__Create(kNoImage, 0, 0xFFFF, 0x20, gTopBarCorners, 0, &kCinemaBarColor, -1);
}

// Removes the black bars.
extern "C" void CutscenePlayer__RemoveBars(CutscenePlayer* self)
{
    if (self->bottomBar) EffectHandle__Release((int)self->bottomBar);
    if (self->topBar) EffectHandle__Release((int)self->topBar);
    self->bottomBar = 0;
    self->topBar = 0;
}

// Switches to the general camera, which the camera commands move.
extern "C" void CutscenePlayer__StartCameras(CutscenePlayer* self)
{
    for (CutsceneCommand* c = self->commands; c; c = c->next)
        if (c->type == kCommand_Camera) CutsceneCommand__SelectCamera(c, 2);
}

static inline void SetCameraMode(CutscenePlayer* self, int type)
{
    CCameraMgr* camera = (CCameraMgr*)(self->view * sizeof(CCameraMgr));      // &gCameraMgr[view] adds in another order
    camera = (CCameraMgr*)((char*)camera + (int)gCameraMgr);
    camera->SetMode(type);
}

// Goes back to the camera from before the cutscene, or to the follow camera.
extern "C" void CutscenePlayer__RestoreCamera(CutscenePlayer* self)
{
    if (self->flags & CUTSCENE_FOLLOW_CAMERA) {
        SetCameraMode(self, kFollowCam);
        FollowCamera__Reset((FollowCamera*)CameraStack__Find(&gCameraMgr[self->view].GetStack(), kFollowCam));
    } else {
        SetCameraMode(self, self->oldCameraMode);
    }
    GeneralCamera__SetUp((GeneralCamera*)CameraStack__Find(&gCameraMgr[self->view].GetStack(), kGeneralCam), self->oldCameraPos);
    ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.SetFov(self->oldFov);
    ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.SetAspect(self->oldAspect);
}

// Command of the actor with that name. The avatar is also found as "tak".
extern "C" CutsceneCommand* CutscenePlayer__FindActorCommand(CutscenePlayer* self, const char* name)
{
    CutsceneCommand* c = self->commands;
    if (c) {
        do {
            if (c->type == kCommand_Actor) {
                if (!strcasecmp(name, "tak") && IsType(c->actor, kClass_Avatar)) break;
                if (!strcasecmp(name, c->actor->ts->info->name)) break;
            }
            c = c->next;
        } while (c);
    }
    return c;
}

// Runs the cutscene for a frame.
extern "C" void CutscenePlayer__Update(CutscenePlayer* self)
{
    if (self->flags & CUTSCENE_SEND_EVENT) {
        CEventDispatcher__Send(&gEvents, EVENT_TO_LEVEL | EVENT_CUTSCENE_STARTED, self->name, 0, 0);
        self->flags &= ~CUTSCENE_SEND_EVENT;
    }
    U32 flags = self->flags;
    if (!(flags & CUTSCENE_RUNNING)) return;
    if (gTime.mode == Clock::kPaused && !(flags & CUTSCENE_STARTED)) return;
    if (flags & CUTSCENE_LOADING) {
        if (!CutscenePlayer__FinishLoading(self)) return;
    }
    if (self->flags & CUTSCENE_STARTED) {
        if (gInput->GetPlayerDevice(0)->IsPressed(PADKEY_A) && CutscenePlayer__Stop(self, 0) == 1) return;
    }
    if ((self->flags & CUTSCENE_FADING_OUT) && Fade__IsFadingOut(0)) return;
    if (self->flags & CUTSCENE_START_SOUND) {
        self->flags &= ~CUTSCENE_START_SOUND;
        if (self->sound[0]) {       // name of the sound
            StreamQueue__Kill(&gSound->dialog);
            if (DialogStreamQueue__QueueWithCallbacks(&gSound->dialog, (const char*)self->sound, (StreamCallback)CutscenePlayer__OnSoundStart, 0, self, 0, 0.0f, 0.0f)) {
                self->flags |= CUTSCENE_WAITS_FOR_SOUND;
                self->soundTimeout = Timer__GetMilliseconds() + 3000;
            }
        }
    }
    // Everything waits for the sound to start, but not longer than 3 seconds.
    if (self->flags & CUTSCENE_WAITS_FOR_SOUND) {
        if (Timer__GetMilliseconds() > self->soundTimeout) CutscenePlayer__OnSoundStart(self, 0);
        return;
    }
    if (self->flags & CUTSCENE_FADE_IN) {
        Fade__StartInPreset(0, 1, 0);
        self->flags &= ~CUTSCENE_FADE_IN;
    }
    if (!(self->flags & CUTSCENE_STARTED)) {
        if (!(self->flags & CUTSCENE_NO_BARS)) CutscenePlayer__AddBars(self);
        CCameraMgr__EnableShake(&gCameraMgr[self->view], 0);
        CutscenePlayer__StartCameras(self);
        PauseMenu__CloseHintBox(gWorld->hud);
        gTime.SetMode(Clock::kNormal);
        gWorld->currentGameSpeed = 1.0f;
        gWorld->gameSpeed = 1.0f;
        Audio__SetMasterDialogVolume(gSound, gGame->setup.sfxVolume);
        if (self->sound[0]) CWorld__DuckVolume(gWorld, 0.2f, 0.3f, 1, 1);
        if (self->flags & CUTSCENE_SHOW_ALL_PARTS) SceneMgr__SetPartitionMode(2);
        self->flags |= CUTSCENE_STARTED;
    }
    if (self->pauseFrames > 0 && --self->pauseFrames == 0) StreamQueue__SetPaused(&gSound->music, 0);
    self->time += gTime.dt;
    if (self->time > self->length) self->time = self->length;
    CutsceneCommand* c;
    for (c = self->commands; c; c = c->next) c->flags &= ~kCommandFlag_Updated;
    for (c = self->commands; c; c = c->next)
        if (!HasFlag(c, kCommandFlag_Updated)) CutsceneCommand__Update(c, self->time);
    if (self->time < self->length) return;
    if (self->flags & CUTSCENE_FADE_OUT) {
        CutscenePlayer__FadeOut(self);
        self->flags &= ~(CUTSCENE_FADE_OUT | CUTSCENE_FADING_OUT);
        for (c = self->commands; c; c = c->next)
            if (c->type == kCommand_Actor && c->actor) CActor__StopAnimationById(c->actor, -1, 0);
    }
    if (!Fade__IsFadingOut(0)) CutscenePlayer__Stop(self, 1);
}

// Callback: the sound has started.
extern "C" void CutscenePlayer__OnSoundStart(CutscenePlayer* self, int) { self->flags &= ~CUTSCENE_WAITS_FOR_SOUND; }

// Fades the screen out: 0 with the first standard fade, 1 to white in half a second.
extern "C" void CutscenePlayer__FadeOut(CutscenePlayer* self)
{
    switch (self->fadeKind) {
    case 0:
        Fade__StartOutPreset(0, 1, 0);
        break;
    case 1: {
        int color = kCutsceneFadeColor;
        Fade__StartOut(0, 0.5f, *(Color*)&color, 1, 0.0f, 0.0f, 1, 0);
        break;
    }
    }
}

// The follow camera comes after the cutscene.
extern "C" void CutscenePlayer__UseFollowCamera(CutscenePlayer* self) { self->flags |= CUTSCENE_FOLLOW_CAMERA; }
