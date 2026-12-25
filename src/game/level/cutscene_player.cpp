// The cutscene player: reads the tokens of a compiled cutscene script, starts, runs and ends a cutscene.
#define OWNS_8003A0A0
#include "game/functions.h"
#include "game/actor.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/level.h"
#include "game/light.h"
#include "game/path.h"
#include "game/sound.h"
#include "game/world.h"

// Tokens of a script. lbl_80373BB4 has their names and value types.
enum CutsceneToken {
    TOKEN_VERSION = 1,
    TOKEN_COUNT = 2,
    TOKEN_AT_LABEL = 3,
    TOKEN_LABEL = 4,
    TOKEN_START = 5,
    TOKEN_LENGTH = 6,
    TOKEN_EVENT_TYPE = 9,
    TOKEN_CURVE_TYPE = 22,
    TOKEN_CURVE = 23,
    TOKEN_X = 24,
    TOKEN_Y = 25,
    TOKEN_Z = 26,
    TOKEN_W = 27,
    TOKEN_SETTINGS = 35,
    TOKEN_RED = 37,
    TOKEN_GREEN = 38,
    TOKEN_BLUE = 39
};

enum CutsceneTokenType {
    TOKEN_TYPE_INT = 0,
    TOKEN_TYPE_FLOAT = 1,
    TOKEN_TYPE_STRING = 2
};

struct CutsceneTokenDef {
    GP(const char) name;
    S32 token;                      // CutsceneToken
    S32 type;                       // CutsceneTokenType
};

// CutsceneCommand::type, the words of the script are in quotes.
enum CutsceneCommandType {
    COMMAND_FILE = 1,               // "file", the header of the script
    COMMAND_ACTOR = 2,              // "MainCharacter", "EnvironmentalActor"
    COMMAND_INSTANCE = 3,
    COMMAND_CAMERA = 4,             // "Camera"
    COMMAND_EMITTER = 5,            // "ParticleEmitter"
    COMMAND_ACTOR_LINK = 14         // "ActorLink"
};

// CutsceneCommand::flags
enum CutsceneCommandFlag {
    COMMAND_POOLED = 0x100,         // one of the records in CutscenePlayer::free
    COMMAND_FREE = 0x200,
    COMMAND_UPDATED = 0x400,        // in this frame
    COMMAND_SHOWN = 0x20000,        // by CutsceneCommand__SetHidden
    COMMAND_HAS_POSITION = 0x40000000,
    COMMAND_HAS_ROTATION = 0x80000000
};

// An animated value of a command.
struct CutsceneCurve {
    S32 type;                       // 1 to 3 position, 4 to 7 rotation, 8 to 10 scale, 11 alpha,
                                    // 12 focal length, 13 and 14 aperture, 17 to 19 colour
    KeyCurveReader reader;
};

// An actor, camera, effect ... of a cutscene with its part of the script.
struct CutsceneCommand {
    S32 unk_000;
    CutsceneCommand* next;          // 0x004
    CutscenePlayer* player;         // 0x008
    S32 index;                      // 0x00C
    S32 parentIndex;                // 0x010, -1 for none
    CutsceneCommand* parent;        // 0x014
    S32 type;                       // 0x018, CutsceneCommandType
    const char* typeName;           // 0x01C
    union {                         // 0x020, next word of the script
        S32* ints;
        F32* floats;
        char* chars;
    } cursor;
    S32 unk_024;
    CActor* actor;                  // 0x028
    Instance* instance;             // 0x02C
    char unk_030[0xC];
    void* emitter;                  // 0x03C, id of an Emitter
    char unk_040[0x10];
    CutsceneCommand* linkChild;     // 0x050, of an ActorLink
    CutsceneCommand* linkParent;    // 0x054, the actor of this command follows a bone of that one
    U8 linkBone;                    // 0x058
    Vec3f linkOffset;               // 0x05C
    Vec3f pos;                      // 0x068
    Vec4f rot;                      // 0x074
    Vec3f scale;                    // 0x084
    char unk_090[0x38];
    Vec3f color;                    // 0x0C8
    char unk_0D4[0x5C];
    U32 flags;                      // 0x130, CutsceneCommandFlag
    char tokenName[100];            // 0x134, the last token that was read
    S32 token;                      // 0x198, CutsceneToken
    S32 tokenType;                  // 0x19C
    S32 intValue;                   // 0x1A0
    F32 floatValue;                 // 0x1A4
    char text[100];                 // 0x1A8
    S32 eventType;                  // 0x20C
    S32 unk_210;
    CutsceneCurve* curves;          // 0x214
    S32 maxCurves;                  // 0x218
    S32 numCurves;                  // 0x21C

    CutsceneCommand();              // 0x80033B20
    ~CutsceneCommand();             // 0x80033B54
};
SIZE_CHECK(CutsceneCommand, 0x220);
OFFSET_CHECK(CutsceneCommand, flags, 0x130);
OFFSET_CHECK(CutsceneCommand, curves, 0x214);

// CutscenePlayer::flags. The script sets some of them with the token "settings".
enum CutsceneFlag {
    CUTSCENE_FADE_IN = 0x1,                 // from a covered screen when it starts
    CUTSCENE_FADE_OUT = 0x2,                // when it ends
    CUTSCENE_FADING_OUT = 0x4,              // the start waits for the end of a fade
    CUTSCENE_LEAVE_CAMERA = 0x10,           // Cutscene__SetLeaveCamera
    CUTSCENE_CAN_SKIP = 0x20,
    CUTSCENE_AMBIENT_CHANGED = 0x40,        // a light command changed the ambient light
    CUTSCENE_LIGHTS_REPLACED = 0x80,        // a light command replaced lights of the scene (SceneLights__SuspendDirectionalLights)
    CUTSCENE_NO_BARS = 0x100,
    CUTSCENE_LIGHTS_WERE_ON = 0x200,
    CUTSCENE_LOADING = 0x400,
    CUTSCENE_RUNNING = 0x800,
    CUTSCENE_REPLACED_OTHER = 0x1000,
    CUTSCENE_START_SOUND = 0x4000,
    CUTSCENE_WAITS_FOR_SOUND = 0x8000,
    CUTSCENE_STARTED = 0x10000,
    CUTSCENE_KEEP_SAVED_CAMERA = 0x20000,   // Cutscene__SetDontSaveCamera
    CUTSCENE_FOLLOW_CAMERA = 0x40000,       // the follow camera comes after it
    CUTSCENE_SEND_EVENT = 0x80000,
    CUTSCENE_CAMERA_FROM_VIEW = 0x100000,   // the first camera curves start at the current view
    CUTSCENE_AT_PLAYER = 0x8000000          // positions are relative to the player
};

const int kEventCutsceneStarted = 0x800A4;
const int kChunkCutsceneScript = 0x403;

extern "C" {
extern CutsceneTokenDef lbl_80373BB4[];
extern S32 lbl_80404E68;                // number of tokens
extern DatabaseTable* lbl_80404C38[10]; // tables of key curves
extern S32 lbl_80404E70;                // number of tables
extern DatabaseFile* lbl_80404E74;      // the cutscene when it has animations
extern Color lbl_80404E78;              // of the bars, black
extern S32 lbl_80404E7C;                // white
extern S32 lbl_80405684;
extern const char* lbl_80390EB0[];      // cutscenes that the save game remembers, "" at the end
extern Vec3f lbl_803D613C;              // zero
// Static locals of CutscenePlayer__AddBars and their guards
extern Vec3f lbl_803BF144[4], lbl_803BF174[4];
extern S32 lbl_80405B70, lbl_80405B74;

int CutsceneCommand__SetHidden(CutsceneCommand* self, int hide);
int CutsceneCommand__NextToken(CutsceneCommand* self, int);
int CutsceneCommand__SeekLabel(CutsceneCommand* self, const char* name);
int CutsceneCommand__ReadCurveType(CutsceneCommand* self);
void Cutscene__CollectKeyCurves();
int CutscenePlayer__Unload(CutscenePlayer* self, int full);
void CutscenePlayer__FreeCommands(CutscenePlayer* self);
void CutscenePlayer__FreeCommand(CutscenePlayer* self, CutsceneCommand* command);
int CutscenePlayer__Stop(CutscenePlayer* self, int force);
int CutscenePlayer__ParseScript(CutscenePlayer* self);
void CutscenePlayer__AddBars(CutscenePlayer* self);
void CutscenePlayer__RemoveBars(CutscenePlayer* self);
void CutscenePlayer__StartCameras(CutscenePlayer* self);
void CutscenePlayer__RestoreCamera(CutscenePlayer* self);
void CutscenePlayer__OnSoundStart(CutscenePlayer* self, int);
void CutscenePlayer__FadeOut(CutscenePlayer* self);
}

// Reads the next token, 0 if it is another one.
static inline int ReadToken(CutsceneCommand* self, int token) { return CutsceneCommand__ExpectToken((char*)self, token, -1, -1); }

// Adds a curve to the command, or replaces the one of the same type.
extern "C" int CutsceneCommand__ReadCurve(CutsceneCommand* self)
{
    int type = CutsceneCommand__ReadCurveType(self);
    if (!type) return 0;
    if (!ReadToken(self, TOKEN_CURVE)) return 0;
    const char* curve = 0;
    int j;
    for (j = 0; j < lbl_80404E70; j++) {
        DatabaseTable* table = lbl_80404C38[j];
        int i;
        for (i = 0; i < table->count; i++) {
            curve = (const char*)dblGetItem(table, i);
            if (!strcasecmp(self->text, curve)) break;      // a KeyCurve starts with its name
            curve = 0;
        }
        if (i < table->count) break;
    }
    if (!curve) return 0;
    int found = 0x7FFFFFFF;
    for (j = 0; j < self->numCurves; j++) {
        if (type == self->curves[j].type) {
            found = j;
            break;
        }
    }
    int n = self->numCurves;
    if (found < n) {
        KeyCurveReader__Start(&self->curves[found].reader, (KeyCurve*)curve);
        return 1;
    }
    if (n >= self->maxCurves) return 0;
    KeyCurveReader__Start(&self->curves[n].reader, (KeyCurve*)curve);
    self->curves[self->numCurves].type = type;
    int count = ++self->numCurves;
    if (self->type == COMMAND_CAMERA && (self->player->flags & CUTSCENE_CAMERA_FROM_VIEW))
        CutsceneCommand__JoinCurveToGameCamera((char*)self, &self->curves[count - 1], 1);
    return 1;
}

// Reads the position.
extern "C" int CutsceneCommand__ReadPosition(CutsceneCommand* self)
{
    if (!ReadToken(self, TOKEN_X)) return 0;
    self->pos.x = self->floatValue;
    Vec3f& pos = self->pos;
    if (!ReadToken(self, TOKEN_Y)) return 0;
    pos.y = self->floatValue;
    if (!ReadToken(self, TOKEN_Z)) return 0;
    pos.z = self->floatValue;
    self->flags |= COMMAND_HAS_POSITION;
    return 1;
}

// Reads the rotation, a quaternion or angles.
extern "C" int CutsceneCommand__ReadRotation(CutsceneCommand* self)
{
    if (!ReadToken(self, TOKEN_X)) return 0;
    self->rot.x = self->floatValue;
    Vec4f& rot = self->rot;
    if (!ReadToken(self, TOKEN_Y)) return 0;
    rot.y = self->floatValue;
    if (!ReadToken(self, TOKEN_Z)) return 0;
    rot.z = self->floatValue;
    if (!ReadToken(self, TOKEN_W)) return 0;
    rot.w = self->floatValue;
    self->flags |= COMMAND_HAS_ROTATION;
    return 1;
}

// Reads the scale.
extern "C" int CutsceneCommand__ReadScale(CutsceneCommand* self)
{
    if (!ReadToken(self, TOKEN_X)) return 0;
    self->scale.x = self->floatValue;
    Vec3f& scale = self->scale;
    if (!ReadToken(self, TOKEN_Y)) return 0;
    scale.y = self->floatValue;
    if (!ReadToken(self, TOKEN_Z)) return 0;
    scale.z = self->floatValue;
    return 1;
}

// Reads the colour.
extern "C" int CutsceneCommand__ReadColor(CutsceneCommand* self)
{
    if (!ReadToken(self, TOKEN_RED)) return 0;
    self->color.x = self->floatValue;
    if (!ReadToken(self, TOKEN_GREEN)) return 0;
    self->color.y = self->floatValue;
    if (!ReadToken(self, TOKEN_BLUE)) return 0;
    self->color.z = self->floatValue;
    return 1;
}

// Hides or shows what the command controls, and its children. Hiding an ActorLink detaches the actor.
extern "C" int CutsceneCommand__SetHidden(CutsceneCommand* self, int hide)
{
    switch (self->type) {
    case COMMAND_ACTOR:
        self->actor->Actor_v11(hide);
        if (IsType(self->actor, kClass_Simple)) CSimple__HideShadow((CSimple*)self->actor, hide);
        break;
    case COMMAND_INSTANCE:
        if (hide) Instance__Hide_80275DE0(self->instance);
        else Instance__Show_80275DD0(self->instance);
        break;
    case COMMAND_EMITTER:
        if (hide) Emitter__Deactivate((U32)self->emitter);
        else Emitter__Activate((U32)self->emitter);
        break;
    case COMMAND_ACTOR_LINK:
        if (self->linkParent) {
            if (hide) CutsceneCommand__LinkToBone((char*)self->linkChild, 0, 0xFF, &lbl_803D613C);
            else CutsceneCommand__LinkToBone((char*)self->linkChild, self->linkParent, self->linkBone, &self->linkOffset);
        }
        break;
    }
    if (hide) self->flags &= ~COMMAND_SHOWN;
    else self->flags |= COMMAND_SHOWN;
    for (CutsceneCommand* c = self->player->commands; c; c = c->next)
        if (c->parent == self) CutsceneCommand__SetHidden(c, hide);
}

// The words of a script are little-endian.
static inline void ReadInt(CutsceneCommand* self, S32& value)
{
    int a = *self->cursor.ints;
    self->cursor.ints++;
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
    float a = *self->cursor.floats;
    self->cursor.floats++;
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
    for (i = 0; i < lbl_80404E68; i++)
        if (lbl_80373BB4[i].token == self->token) break;
    if (i == lbl_80404E68) return 0;
    strcpy(self->tokenName, lbl_80373BB4[i].name);
    int type = lbl_80373BB4[i].type;
    switch (type) {
    case TOKEN_TYPE_INT:
        self->tokenType = type;
        ReadInt(self, self->intValue);
        break;
    case TOKEN_TYPE_FLOAT:
        self->tokenType = type;
        ReadFloat(self, self->floatValue);
        break;
    case TOKEN_TYPE_STRING:
        self->tokenType = type;
        strcpy(self->text, self->cursor.chars);
        self->cursor.chars += (strlen(self->text) + 4) & ~3;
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
    } while (self->token != TOKEN_LABEL || strcasecmp(label, self->text));
    return 1;
}

// Name of a token, null if it is unknown.
extern "C" const char* CutsceneCommand__GetTokenName(CutsceneCommand*, int token)
{
    int i;
    for (i = 0; i < lbl_80404E68; i++)
        if (token == lbl_80373BB4[i].token) break;
    if (i == lbl_80404E68) return 0;
    return lbl_80373BB4[i].name;
}

// Reads the type of the next event.
extern "C" int CutsceneCommand__ReadEventType(CutsceneCommand* self)
{
    if (!ReadToken(self, TOKEN_EVENT_TYPE)) return 0;
    self->eventType = self->intValue;
    return 1;
}

// Reads CutsceneCurve::type, 0 if it is missing.
extern "C" int CutsceneCommand__ReadCurveType(CutsceneCommand* self)
{
    if (!ReadToken(self, TOKEN_CURVE_TYPE)) return 0;
    return self->intValue;
}

// Covers a scene with a colour. The flags are those of a "FadeDuringCutScene" command.
extern "C" void Scene__SetFadeColor(Scene* scene, Color4* color, U32 flags)
{
    int mode = 0;
    switch (flags & 0xC0000) {
    case 0:
        break;
    case 0x40000:
        mode = 1;
        break;
    case 0x80000:
        mode = 2;
        break;
    case 0xC0000:
        mode = 3;
        break;
    }
    if (flags & 0x100000) mode |= 0x10;
    if (!(flags & 0x200000)) mode |= 0x20;
    Color4 c = *color;
    Scene__SetOverlay(scene, &c, mode);
}

// Collects the key curves of all loaded databases.
extern "C" void Cutscene__CollectKeyCurves()
{
    lbl_80404E70 = 0;
    for (void* file = Database__FirstObject(kObjectDatabaseFile); file; file = Database__NextObject())
        for (void* table = Database__FindObjectByType(file, kChunkKeyCurves, 0, 0, 0, 0, 0, 0); table; table = Database__NextRecord())
            lbl_80404C38[lbl_80404E70++] = (DatabaseTable*)table;
}

CutscenePlayer::CutscenePlayer()
{
    uberFile = 0;
    text = 0;
    unk_0C = 0;
    databases[0] = 0;
    databases[1] = 0;
    databases[2] = 0;
    commands = 0;
    bottomBar = 0;
    topBar = 0;
    flags = 0;
    unk_A4 = 0;
    CutsceneCommand** record = free;
    for (int i = kNumCommands; i; i--) {
        CutsceneCommand* c = new CutsceneCommand;
        *record++ = c;
        CutsceneCommand__InitPooled((char*)c);
    }
}

// Frees the cutscene and undoes its global effects; full: also the command records. Returns whether one was loaded.
extern "C" int CutscenePlayer__Unload(CutscenePlayer* self, int full)
{
    bool wasLoaded = true;
    if (!self->unk_0C) wasLoaded = false;
    self->flags &= ~CUTSCENE_RUNNING;
    if (self->databases[0]) Database__UnloadFile(self->databases[0], 0);
    if (self->databases[1]) Database__UnloadFile(self->databases[1], 0);
    if (self->databases[2]) Database__UnloadFile(self->databases[2], 0);
    if (self->text) MemFree(self->text);
    self->unk_0C = 0;
    self->databases[0] = 0;
    self->databases[1] = 0;
    self->databases[2] = 0;
    self->text = 0;
    lbl_80404E74 = 0;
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
    if (self->flags & CUTSCENE_LIGHTS_WERE_ON) lbl_803D617C.enabled = 1;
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
        if (HasFlag(self->free[i], COMMAND_FREE)) break;
    if (i != CutscenePlayer::kNumCommands) {
        self->free[i]->flags &= ~COMMAND_FREE;
        CutsceneCommand__Reset(self->free[i], 0);
        return self->free[i];
    }
    return new CutsceneCommand;
}

// Ends a command and gives its record back.
extern "C" void CutscenePlayer__FreeCommand(CutscenePlayer* self, CutsceneCommand* command)
{
    CutsceneCommand__Release((char*)command);
    if (HasFlag(command, COMMAND_POOLED)) command->flags |= COMMAND_FREE;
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
    self->unk_64 = view;
    self->unk_58 = 0;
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
    self->unk_A4 = 30;              // frames until the streams go on
    self->uberFile = UberFile__OpenAsync(path, (int*)&self->text, (int*)&self->textSize);
    if (!self->uberFile) {
        char message[100];
        sprintf(message, "Cut scene \"%s\" plays here.", name);
        HintTable__ShowCustom(&gGame->hints, 3.0f, (int)message, 1);
        Debug__ReportMissingFile((int)path, 1);
        return 0;
    }
    BeginLoading(self, gWorld);
    CWorld* world = gWorld;
    world->inputDisabled = 1;
    world->GetPlayer(0)->invulnerableTime = 10000.0f;
    int i;
    for (i = 0; strcasecmp(name, lbl_80390EB0[i]) && lbl_80390EB0[i][0]; i++)
        ;
    if (lbl_80390EB0[i][0]) CPersistentData__SetInt(&gGame->persistentData, lbl_80390EB0[i], 1);
    world = gWorld;
    self->unk_A8 = 0.0f;
    world->fadeInFrame = 0x7FFFFFFF;
    return 1;
}

// Finishes the start once the file is loaded: saves the camera and the place of the player and reads the script.
// 0 while it loads or if it fails.
extern "C" int CutscenePlayer__FinishLoading(CutscenePlayer* self)
{
    int size;
    if (!FileHandle__WaitForCompletion(self->uberFile, 0, 0, 0, &size)) return 0;
    self->flags &= ~CUTSCENE_LOADING;
    FileHandle__Close(self->uberFile, 0);
    self->uberFile = 0;
    DBFileMgr__PushFlags();
    DBFileMgr__SetFlags(4);
    self->databases[0] = (void*)Database__LoadFromMemory("cutscene.cut", (int)self->text, (int)self->textSize, 0, 0, 0);
    DBFileMgr__PopFlags();
    if (!self->databases[0]) goto fail;
    self->text = 0;
    strcpy(self->movie, "");
    if (lbl_803D617C.IsActive()) self->flags |= CUTSCENE_LIGHTS_WERE_ON;
    if (!(self->flags & (CUTSCENE_KEEP_SAVED_CAMERA | CUTSCENE_REPLACED_OTHER))) {
        self->oldCameraMode = gCameraMgr[self->unk_64].stack.CurrentId();
        self->oldCameraPos = GeneralCamera__GetUp((GeneralCamera*)CameraList__Find(&gCameraMgr[self->unk_64].GetStack(), kGeneralCam));
        self->oldFov = ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.fov;
        self->oldAspect = ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.aspect;
    }
    {
        CWorld* world = gWorld;
        self->flags &= ~CUTSCENE_KEEP_SAVED_CAMERA;
        self->playerPos = world->GetPlayer(0)->pos;
        self->playerYaw = world->GetPlayer(0)->yaw;
        ((Mtx44*)self->unk_BC)->SetIdentity();
        if (world->GetPlayer(0)->mode == AVATAR_MODE_ROAM
            && AvatarModeRoam__GetStateId(world->GetPlayer(0)->CurrentMode()) == AVATAR_ROAM_FLEA) {
            self->oldCameraMode = kFollowCam;
            self->flags |= CUTSCENE_FOLLOW_CAMERA;
        }
    }
    {
        int scriptSize;     // not used
        self->unk_0C = (int)dblFindSection(kChunkCutsceneScript, "1000", self->databases[0], (int)&scriptSize);
    }
    if (dblFindSection(kChunkAnimations, "1000", self->databases[0], 0)) lbl_80404E74 = (DatabaseFile*)self->databases[0];
    Cutscene__CollectKeyCurves();
    if (self->flags & 0x2000) {
        fn_802752B8(1);
        lbl_80405684 = 1;
    }
    if (!CutscenePlayer__ParseScript(self)) {
    fail:
        CutscenePlayer__Stop(self, 1);
        return 0;
    }
    fn_802752B8(0);
    lbl_80405684 = 0;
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
    CCameraMgr__EnableShake(&gCameraMgr[self->unk_64], 1);
    if (!(self->flags & CUTSCENE_LEAVE_CAMERA)) CutscenePlayer__RestoreCamera(self);
    CWorld* world = gWorld;
    world->inputDisabled = 0;
    CWorld__SetPlayerControl(world, 1);
    gWorld->GetPlayer(0)->invulnerableTime = 0.0f;
    return 1;
}

static inline int ReadCommand(CutsceneCommand* c, void* script, int size, CutsceneCommand* next, CutscenePlayer* self)
{
    return CutsceneCommand__Read((char*)c, (int)script, size, (int)next, (int)self, (self->flags >> 3) & 1);
}

// Reads the script: the header, then the commands, whose labels it lists. Then finds the parents.
extern "C" int CutscenePlayer__ParseScript(CutscenePlayer* self)
{
    CutsceneCommand* file = CutscenePlayer__AllocCommand(self);
    ReadCommand(file, (void*)self->unk_0C, self->unk_10, 0, self);
    if (file->type != COMMAND_FILE) return 0;
    if (!ReadToken(file, TOKEN_VERSION)) return 0;
    if (file->floatValue != 1.3f) return 0;
    if (!ReadToken(file, TOKEN_START)) return 0;
    self->startTime = file->floatValue;
    if (!ReadToken(file, TOKEN_LENGTH)) return 0;
    self->length = file->floatValue;
    if (self->length <= 0.0f) return 0;
    if (CutsceneCommand__ReadOptionalToken((char*)file, TOKEN_SETTINGS)) {
        U32 settings = file->intValue;
        self->flags |= settings;
    }
    if (!ReadToken(file, TOKEN_COUNT)) return 0;
    self->numCommands = file->intValue;
    for (int i = 0; i < self->numCommands; i++) {
        if (!ReadToken(file, TOKEN_AT_LABEL)) return 0;
        char* cursor = file->cursor.chars;
        if (!CutsceneCommand__SeekLabel(file, file->text)) return 0;
        CutsceneCommand* c = CutscenePlayer__AllocCommand(self);
        if (ReadCommand(c, file->cursor.chars, self->unk_10, self->commands, self))
            self->commands = c;
        else
            CutscenePlayer__FreeCommand(self, c);
        file->cursor.chars = cursor;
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
    if (!lbl_80405B70) {
        Vec3f* corner = lbl_803BF144;
        corner->Set(0.0f, 0.0f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.0f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.05f, 0.0f);
        corner++;
        corner->Set(0.0f, 0.05f, 0.0f);
        lbl_80405B70 = 1;
    }
    if (!lbl_80405B74) {
        Vec3f* corner = lbl_803BF174;
        corner->Set(0.0f, 0.95f, 0.0f);
        corner++;
        corner->Set(1.0f, 0.95f, 0.0f);
        corner++;
        corner->Set(1.0f, 1.0f, 0.0f);
        corner++;
        corner->Set(0.0f, 1.0f, 0.0f);
        lbl_80405B74 = 1;
    }
    self->bottomBar = (void*)EffectHandle__Create(kNoImage, 0, 0xFFFF, 0x20, lbl_803BF144, 0, &lbl_80404E78, -1);
    self->topBar = (void*)EffectHandle__Create(kNoImage, 0, 0xFFFF, 0x20, lbl_803BF174, 0, &lbl_80404E78, -1);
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
        if (c->type == COMMAND_CAMERA) CutsceneCommand__SelectCamera((char*)c, 2);
}

static inline void SetCameraMode(CutscenePlayer* self, int type)
{
    CCameraMgr* camera = (CCameraMgr*)(self->unk_64 * sizeof(CCameraMgr));      // not &gCameraMgr[...]: other code
    camera = (CCameraMgr*)((char*)camera + (int)gCameraMgr);
    camera->SetMode(type);
}

// Goes back to the camera from before the cutscene, or to the follow camera.
extern "C" void CutscenePlayer__RestoreCamera(CutscenePlayer* self)
{
    if (self->flags & CUTSCENE_FOLLOW_CAMERA) {
        SetCameraMode(self, kFollowCam);
        FollowCamera__Reset((FollowCamera*)CameraList__Find(&gCameraMgr[self->unk_64].GetStack(), kFollowCam));
    } else {
        SetCameraMode(self, self->oldCameraMode);
    }
    GeneralCamera__SetUp((GeneralCamera*)CameraList__Find(&gCameraMgr[self->unk_64].GetStack(), kGeneralCam), self->oldCameraPos);
    ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.SetFov(self->oldFov);
    ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.SetAspect(self->oldAspect);
}

// Command of the actor with that name. The avatar is also found as "tak".
extern "C" CutsceneCommand* CutscenePlayer__FindActorCommand(CutscenePlayer* self, const char* name)
{
    CutsceneCommand* c = self->commands;
    if (c) {
        do {
            if (c->type == COMMAND_ACTOR) {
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
        CEventDispatcher__Send((char*)&gEvents, kEventCutsceneStarted, (int)self->name, 0, 0);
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
        if (self->movie[0]) {       // name of the sound
            StreamQueue__Kill(&gSound->dialog);
            if (DialogStreamQueue__QueueWithCallbacks(&gSound->dialog, (const char*)self->movie, (StreamCallback)CutscenePlayer__OnSoundStart, 0, self, 0, 0.0f, 0.0f)) {
                self->flags |= CUTSCENE_WAITS_FOR_SOUND;
                self->unk_A0 = Timer__GetMilliseconds() + 3000;
            }
        }
    }
    // Everything waits for the sound to start, but not longer than 3 seconds.
    if (self->flags & CUTSCENE_WAITS_FOR_SOUND) {
        if (Timer__GetMilliseconds() > self->unk_A0) CutscenePlayer__OnSoundStart(self, 0);
        return;
    }
    if (self->flags & CUTSCENE_FADE_IN) {
        Fade__StartInPreset(0, 1, 0);
        self->flags &= ~CUTSCENE_FADE_IN;
    }
    if (!(self->flags & CUTSCENE_STARTED)) {
        if (!(self->flags & CUTSCENE_NO_BARS)) CutscenePlayer__AddBars(self);
        CCameraMgr__EnableShake(&gCameraMgr[self->unk_64], 0);
        CutscenePlayer__StartCameras(self);
        PauseMenu__CloseHintBox(gWorld->hud);
        gTime.SetMode(Clock::kNormal);
        gWorld->currentGameSpeed = 1.0f;
        gWorld->gameSpeed = 1.0f;
        Audio__SetMasterDialogVolume(gSound, gGame->setup.sfxVolume);
        if (self->movie[0]) CWorld__DuckVolume(gWorld, 0.2f, 0.3f, 1, 1);
        if (self->flags & 0x4000000) SceneMgr__SetPartitionMode(2);
        self->flags |= CUTSCENE_STARTED;
    }
    if (self->unk_A4 > 0 && --self->unk_A4 == 0) StreamQueue__SetPaused(&gSound->music, 0);
    self->time += gTime.dt;
    if (self->time > self->length) self->time = self->length;
    CutsceneCommand* c;
    for (c = self->commands; c; c = c->next) c->flags &= ~COMMAND_UPDATED;
    for (c = self->commands; c; c = c->next)
        if (!HasFlag(c, COMMAND_UPDATED)) CutsceneCommand__Update((char*)c, self->time);
    if (self->time < self->length) return;
    if (self->flags & CUTSCENE_FADE_OUT) {
        CutscenePlayer__FadeOut(self);
        self->flags &= ~(CUTSCENE_FADE_OUT | CUTSCENE_FADING_OUT);
        for (c = self->commands; c; c = c->next)
            if (c->type == COMMAND_ACTOR && c->actor) CActor__StopAnimationById(c->actor, -1, 0);
    }
    if (!Fade__IsFadingOut(0)) CutscenePlayer__Stop(self, 1);
}

// Callback: the sound has started.
extern "C" void CutscenePlayer__OnSoundStart(CutscenePlayer* self, int) { self->flags &= ~CUTSCENE_WAITS_FOR_SOUND; }

// Fades the screen out: 0 with the first standard fade, 1 to white in half a second.
extern "C" void CutscenePlayer__FadeOut(CutscenePlayer* self)
{
    switch (self->unk_58) {
    case 0:
        Fade__StartOutPreset(0, 1, 0);
        break;
    case 1: {
        int color = lbl_80404E7C;
        Fade__StartOut(0, 0.5f, &color, 1, 0.0f, 0.0f, 1, 0);
        break;
    }
    }
}

// The follow camera comes after the cutscene.
extern "C" void CutscenePlayer__UseFollowCamera(CutscenePlayer* self) { self->flags |= CUTSCENE_FOLLOW_CAMERA; }
