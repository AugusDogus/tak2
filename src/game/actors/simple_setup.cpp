// CSimple: how it is set up from the settings of the level: model, place, rotation, box, animation, AI script and target.
#define OWNS_80201F68
#include "game/functions.h"
#include "game/actor.h"
#include "game/chain.h"
#include "game/events.h"
#include "game/files.h"
#include "game/lodbounds.h"
#include "game/model.h"
#include "game/rigid_body.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/texture.h"
#include "game/variables.h"

#define kNoSetting 3.39e38f         // what Attr__ReadFloat returns for a missing value

enum {
    kNoIntSetting = 0x7FFFFFFF,     // what Attr__ReadInt returns for a missing value
    kModelLit = 0x100,              // Model::flags
    kAiParameters = 8,              // most parameters that a level gives to an AI script
    kInstanceStateCopied = 0x80,    // bits of Instance::state taken from the instance of the level
    kInstanceFlagsCopied = 0x7640   // and of Instance::flags
};

// Variables of the scene code, the ones that decide in which visibility set a new instance goes.
struct VisibilityState {
    char unk_0[0x30];
    S32 enabled;                    // 0x30, instances are put into sets
    S32 useParts;                   // 0x34, looks for the part of a set that the instance is in
};

extern "C" {
extern S32 gShadows;
extern char gAttrReader[];          // reader of the level settings
extern VisibilityState lbl_803D6A08;
extern char lbl_803A8040[0x64];     // directory of the models, set by CSimple__SetModelPath, may be empty
extern S32 lbl_804056EC;            // id of the event that an object gets when it is destroyed, 0 for none
extern const S32 lbl_80407060;      // kChainWind

// Places for the point names "dummy" to "dummy3", static in CSimple__ReadAIParameters, and their guards.
extern Vec3f lbl_803D5568, lbl_803D5578, lbl_803D5588, lbl_803D5598;
extern S32 lbl_80405F94, lbl_80405F98, lbl_80405F9C, lbl_80405FA0;

ModelRef* LoadModel(LoadContext* files, const char* name, const char* path, int) asm("LoadModelDBL");
Instance* FindInstance(LoadContext* files, const char* name, int, int) asm("LoadContext__FindInstanceByName");
Vec3f* FindPoint(LoadContext* files, const char* name, int) asm("NamedPoint__FindByName");
CSimple* FindActor(const char* name) asm("CActorMgr__FindSimpleByName");
TextureAnim* CreateTextureAnim(TextureSet* set) asm("TextureAnim__CreateForSet");
void RefreshUvFlag(TextureAnim* anim) asm("TextureAnim__RefreshUvFlag");
void SetVarString(ts_Actor* ts, int thread, const char* name, const char* value) asm("Script__SetStringVariable");

void CSimple__SetModelName(CSimple* self, const char* name);
int CSimple__ReadTarget(CSimple* self);
int CSimple__SetBoxSizeX(CSimple* self, float size);
void CSimple__SetBoxSizeY(CSimple* self, float size);
int CSimple__SetBoxSizeZ(CSimple* self, float size);
void CSimple__TightenBoxXZ(CSimple* self);
void CSimple__SetAngleX(CSimple* self, float angle);
void CSimple__SetAngleY(CSimple* self, float angle);
void CSimple__SetAngleZ(CSimple* self, float angle);
void CSimple__SetRotVelX(CSimple* self, float speed);
void CSimple__SetRotVelY(CSimple* self, float speed);
void CSimple__SetRotVelZ(CSimple* self, float speed);
void CSimple__SetScale(CSimple* self, const Vec3f* scale);
}

// Next setting of the section, by either of two names.
#define READ_STRING(key, oldKey) Attr__ReadString(gAttrReader, key, oldKey)
#define READ_INT(key, oldKey) Attr__ReadInt(gAttrReader, key, oldKey)
#define READ_FLOAT(key, oldKey) Attr__ReadFloat(gAttrReader, key, oldKey)

// Inlined where an actor is destroyed.
inline ActorInterface::~ActorInterface() {}

CSimple::~CSimple()
{
    CProtagonist* parent = (CProtagonist*)CProtagonist__GetParent(this);
    if (parent) {
        if (IsType(parent, kClass_Simple)) ((CSimple*)parent)->ProtagonistOff(this);
        CProtagonist__AttachTo(this, 0);
    }
    if (shadow) {
        if (gShadows) Render__DeleteShadow((void*)gShadows, (int*)&shadow);
    }
    if (lbl_804056EC) CSimple::HandleEvent(lbl_804056EC, 0, this);
}

extern "C" {
// Sets the name.
void CSimple__SetName(CSimple* self, const char* name)
{
    strncpy(self->name, name, sizeof(self->name));
    self->name[sizeof(self->name) - 1] = 0;
}

// Sets the name of the model.
void CSimple__SetModelName(CSimple* self, const char* name)
{
    strncpy(self->modelName, name, sizeof(self->modelName));
    self->modelName[sizeof(self->modelName) - 1] = 0;
}

// Sets the directory that the setup loads models from. It is cut off after 31 characters.
int CSimple__SetModelPath(void* unused, const char* path)
{
    strncpy(lbl_803A8040, path, sizeof(lbl_803A8040));
    lbl_803A8040[0x1F] = 0;
}

// Forgets the settings, when their file is closed.
void CSimple__ClearAttributes(CSimple* self)
{
    self->hasAttributes = 0;
    self->readerArg1 = 0;
    self->readerArg0 = 0;
}
}

static inline bool Near(float a, float b) { return Abs(a - b) < 0.0000001f; }

// Movement of the texture coordinates. Each change updates kTextureAnim_HasUv.
static inline void SetU(TextureAnim* t, float v) { t->u = v; RefreshUvFlag(t); }
static inline void SetV(TextureAnim* t, float v) { t->v = v; RefreshUvFlag(t); }
static inline void SetAngle(TextureAnim* t, float v) { t->angle = v; RefreshUvFlag(t); }
static inline void SetUSpeed(TextureAnim* t, float v) { t->uSpeed = v; RefreshUvFlag(t); }
static inline void SetVSpeed(TextureAnim* t, float v) { t->vSpeed = v; RefreshUvFlag(t); }
static inline void SetSpin(TextureAnim* t, float v) { t->spin = v; RefreshUvFlag(t); }
// Frames per second
static inline float FrameRate(const TextureAnim* t) { return 1000.0f / (float)t->frameTime; }
static inline void SetFrameRate(TextureAnim* t, float rate)
{
    if (rate == 0.0f) t->frameTime = -1;
    else t->frameTime = (int)(1000.0f / rate);
}

// Animates the texture as the instance of the level does.
static inline void CopyTextureAnim(CSimple* self)
{
    if (self->sourceInstance && self->sourceInstance->textureAnim && (self->sourceInstance->textureAnim->flags & kTextureAnim_HasUv)) {
        if (!self->ts->textureAnim) {
            self->ts->textureAnim = CreateTextureAnim(self->ts->model->textures);
            if (!self->ts->textureAnim) return;
        }
        SetU(self->ts->textureAnim, self->sourceInstance->textureAnim->u);
        SetUSpeed(self->ts->textureAnim, self->sourceInstance->textureAnim->uSpeed);
        SetV(self->ts->textureAnim, self->sourceInstance->textureAnim->v);
        SetVSpeed(self->ts->textureAnim, self->sourceInstance->textureAnim->vSpeed);
        SetAngle(self->ts->textureAnim, self->sourceInstance->textureAnim->angle);
        SetSpin(self->ts->textureAnim, self->sourceInstance->textureAnim->spin);
    }
    TextureAnim* anim = self->ts->textureAnim;
    if (anim) {
        if (self->sourceInstance && self->sourceInstance->textureAnim) SetFrameRate(anim, FrameRate(self->sourceInstance->textureAnim));
        else anim->frameTime = -1;
    }
}

static inline void SetBox(ObbShape& shape, const Aabb& b)
{
    shape.box.Set(b.lo, b.hi);
    shape.radius = shape.box.hi.Length();
    { Vec3f u, v, w; }              // only its stack space remains
}
static inline void SetFrame(ObbShape& shape, Mtx33* rot, Vec3f* pos)
{
    shape.rot = rot;
    shape.pos = pos;
}
static inline void SetBox(CSimple* self, const Aabb& b, int lockCenter)
{
    SetBox(self->box, b);
    self->obbInWorldLocked = lockCenter;
    self->UpdateObbCenter();
}
// Moves the center of the box by a vector of the unscaled model.
static inline void ShiftBox(CSimple* self, const Vec3f& d)
{
    self->obbCenterLocal += d * Mat33(self->scale);
    self->obbCenter = self->obbCenterLocal * self->rot + self->pos;
}

// Rotations about one axis, and *rot turned by them.
struct RotY : Mat33 { RotY(float a) { SetRotY(a); } };
struct RotZ : Mat33 { RotZ(float a) { SetRotZ(a); } };
static inline void TurnY(Mtx33& rot, float a) { RotY r(a); rot.Mul(r); }
static inline void TurnZ(Mtx33& rot, float a) { RotZ r(a); rot.Mul(r); }

static inline void SetSaveKind(CSimple* self, U32 kind) { self->saveKey = kind | (self->saveKey & SAVE_GAME_NUMBER_MASK); }
static inline void GetPath(char* path) { strcpy(path, gDataPath.path); }
static inline int PartCount(const SecondaryModelSet* set) { return set->count; }
static inline Instance& Part(SecondaryModelSet* set, int i) { return set->instances[i]; }

// Setup. With settings, the instance of the level that they name is replaced: its model (unless they name another one), its
// place and its look are taken over. Without them it is a new object with the model `name`. Returns 0 when no name is
// given or no model is found.
int CSimple::Simple_v45()
{
    char* instName = name;
    float f;
    char* s;
    fn_801E1DF8(gAttrReader, readerArg0, readerArg1);
    activeLOD = 2;
    forceFirstFrame = 1;
    shadow = 0;
    if (hasAttributes) instName = PropertyStream__ReadInstanceName(gAttrReader);
    if (!instName) {
        CmdCon__PrintNotify(gConsole, ">>>>>>>>>>>>>>No instance name found in XML/OA entity\n<<<<<<<<<<<<<<<<");
        return 0;
    }
    if (hasAttributes) sourceInstance = FindInstance(&gDataPath, instName, 0, 0);

    int ownModel = 0;
    ModelRef model;
    if (!sourceInstance) {
        const char* used = instName;
        char* path = lbl_803A8040;
        if (!*path) path = 0;
        ModelRef* found = LoadModel(&gDataPath, instName, path, 0);
        if (!found) {
            if (hasAttributes) {
                fn_801E1DFC(gAttrReader);
                used = READ_STRING("model_name", "model_name");
                if (used) found = LoadModel(&gDataPath, used, path, 0);
            }
            if (!found) {
                CmdCon__PrintNotify(gConsole, ">>>>>>>>>>>>>Could not find replace geometry for instance %s<<<<<<<<<<<<<<<<<<<\n", instName);
                return 0;
            }
        }
        model = *found;
        ownModel = 1;
        CSimple__SetModelName(this, used);
    } else {
        ts->unk_98 = sourceInstance->unk_98;
        ts->unk_98 = sourceInstance->unk_98;
        Database__GetReferenceStorage(sourceInstance, &model);
        fn_801E1DFC(gAttrReader);
        if (READ_INT("replace_model", "replace_model")) {
            const char* s = READ_STRING("model_name", "unsupported_key");
            if (!s || !*s || !strcmp(s, "None")) {
                s = READ_STRING("env_name", "unsupported_key");
                if (!s || !*s || !strcmp(s, "None")) s = model.model->name;
            }
            const char* path = READ_STRING("alternate_load_path", "unsupported_key");
            if (path && !*path) path = 0;
            ModelRef* found = LoadModel(&gDataPath, s, path, 0);
            if (found) {
                model = *found;
                ownModel = 1;
                CSimple__SetModelName(this, s);
            }
        }
    }
    lbl_803D6A08.enabled = 0;
    int ok = CProtagonist::Actor_v07(&model);
    lbl_803D6A08.enabled = 1;
    if (!ok) return 0;

    if (sourceInstance) {
        F32 sx, sy, sz, a, b, c;
        Matrix__Decompose(&sourceInstance->mtx, &rot, &pos, &sx, &sy, &sz, &a, &b, &c);
        if (!(Abs(sx - 1.0f) >= 0.0001f)) sx = 1.0f;
        if (!(Abs(sy - 1.0f) >= 0.0001f)) sy = 1.0f;
        if (!(Abs(sz - 1.0f) >= 0.0001f)) sz = 1.0f;
        sourceScale.Set(sx, sy, sz);
    }
    ZeroVec(vel);
    strcpy(ts->actorInfo.name, instName);

    // The colours of the vertices only fit the same model.
    if (!sourceInstance || ownModel) {
        for (int i = 0; i < 2; i++) ts->colors[i] = 0;
    } else {
        for (int i = 0; i < 2; i++) ts->colors[i] = sourceInstance->colors[i];
        ts->state &= ~1;
        ts->state |= sourceInstance->state & 1;
        ts->flags &= ~0x80;
        ts->flags |= sourceInstance->flags & 0x80;
    }
    if (sourceInstance) {
        ts->flags &= ~kInstanceFlagsCopied;
        ts->flags |= sourceInstance->flags & kInstanceFlagsCopied;
        ts->state &= ~kInstanceStateCopied;
        ts->state |= sourceInstance->state & kInstanceStateCopied;
        if (secondaryModels) {
            for (int i = 0; i < PartCount(secondaryModels); i++) {
                Instance& part = Part(secondaryModels, i);
                part.flags &= ~kInstanceFlagsCopied;
                part.flags |= sourceInstance->flags & kInstanceFlagsCopied;
                part.state &= ~kInstanceStateCopied;
                part.state |= sourceInstance->state & kInstanceStateCopied;
            }
        }
        ts->lightMask = sourceInstance->lightMask;
        ts->lightScale = sourceInstance->lightScale;
        if ((ts->model->flags & kModelLit) && sourceInstance->lightMask == 0) {
            ts->lightMask |= 7;
            ts->lightScale = 1.0f;
        }
        float sourceDistance = sourceInstance->fadeDistance;
        if (!Near(sourceDistance, kNoSetting) && !Near(sourceDistance, 0.0f)) ts->fadeDistance = sourceDistance;
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "InstanceSettings");
        float distance = READ_FLOAT("simple_fadeout_distance", "simple_fadeout_distance");
        if (!Near(distance, kNoSetting) && !Near(distance, 0.0f)) ts->fadeDistance = distance;
        if (ts->fadeDistance == 0.0f) {
            distance = READ_FLOAT("simple_close_fadeout_distance", "simple_close_fadeout_distance");
            if (!Near(distance, kNoSetting) && !Near(distance, 0.0f)) ts->fadeDistance = -distance;
        }
    } else {
        if (ts->model->flags & kModelLit) {
            ts->lightMask |= 7;
            ts->lightScale = 1.0f;
        }
    }

    CopyTextureAnim(this);
    ZeroVec(angVel);
    rotatingToX = 0;
    rotatingToY = 0;
    rotatingToZ = 0;
    ZeroVec(rotateDelay);
    rotateDelayed = 0;
    ZeroVec(scaleRate);
    ZeroVec(scaleDelay);
    scaling = 0;
    scaleDelayed = 0;
    dieAtTargetScale[0] = 0;
    dieAtTargetScale[1] = 0;
    dieAtTargetScale[2] = 0;
    alphaRate = 0.0f;
    dieAtTargetAlpha = 0;
    fadeOutBeforeRemoval = 0;
    CSimple__SetSurfaceTypeByName(this, "Default", 0);
    skipScatterUpdate = 0;
    envActiveLocked = 0;
    support = 0;
    carrier = 0;
    carrierDelta.Set(kNoSetting, kNoSetting, kNoSetting);
    Matrix3__ToEulerAngles(&rot, &angles);
    turned = 0;
    {
        float x = WrapPi(X(angles));
        float y = WrapPi(Y(angles));
        float z = WrapPi(Z(angles));
        Self(angles).Set(x, y, z);
    }
    protagonistOn = 0;
    eventLabel = -1;

    // The box around the model. When the model starts at the ground, so does the box.
    Vec3f lo, hi;
    lo = ts->GetBox(0.0f)->lo;
    hi = ts->GetBox(0.0f)->hi;
    Vec3f half = (hi - lo) * 0.5f;
    obbCenterLocal = lo + half;
    if (!(Abs(Y(lo)) >= 0.001f)) SetY(obbCenterLocal, half.y);
    obbCenterUnscaled = obbCenterLocal;
    Aabb b;
    b.lo = -half;
    b.hi = half;
    SetBox(this, b, 0);
    SetFrame(box, &rot, &obbCenter);
    obbHalfSize = box.box.hi;
    boundingRadius = ts->radius;
    scale.Set(1.0f, 1.0f, 1.0f);
    if (X(sourceScale) != 1.0f || Y(sourceScale) != 1.0f || Z(sourceScale) != 1.0f) {
        PORT_TEMP(Vec3f, one)(1.0f, 1.0f, 1.0f);
        CSimple__SetScale(this, &one);
    }
    if (sourceInstance && (sourceInstance->flags & kInstanceHidden)) Actor_v11(1);
    ignoreInterface = 0;
    ignoredActor = 0;
    ignoreActor = 0;
    ZeroVec(modelOffset);
    shifted = 0;
    shiftIsLocal = 0;
    hasTarget = 0;
    ZeroVec(targetPos);
    targetYVel = 0.0f;
    targetPeakHeight = 0.0f;

    if (hasAttributes) {
        strcpy(name, "No name");
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "simple_info");
        s = READ_STRING("env_name", "name");
        if (s && *s) {
            strncpy(name, s, sizeof(name));
            name[sizeof(name) - 1] = 0;
        }
        actorType = -1;
        // Degrees per second
        f = READ_FLOAT("simple_x_rotation", "x_rotation");
        if (f != kNoSetting) CSimple__SetRotVelX(this, Rad(f));
        f = READ_FLOAT("simple_y_rotation", "y_rotation");
        if (f != kNoSetting) CSimple__SetRotVelY(this, Rad(f));
        f = READ_FLOAT("simple_z_rotation", "z_rotation");
        if (f != kNoSetting) CSimple__SetRotVelZ(this, Rad(f));
        // Degrees
        int v = READ_INT("simple_x_init_rotation_override", "x_init_rotation_override");
        if (v != kNoIntSetting && v) {
            f = READ_FLOAT("simple_x_init_rotation", "x_init_rotation");
            if (f != kNoSetting) CSimple__SetAngleX(this, WrapPi(Rad(f)));
        }
        v = READ_INT("simple_y_init_rotation_override", "y_init_rotation_override");
        if (v != kNoIntSetting && v) {
            f = READ_FLOAT("simple_y_init_rotation", "y_init_rotation");
            if (f != kNoSetting) CSimple__SetAngleY(this, WrapPi(Rad(f)));
        }
        v = READ_INT("simple_z_init_rotation_override", "z_init_rotation_override");
        if (v != kNoIntSetting && v) {
            f = READ_FLOAT("simple_z_init_rotation", "z_init_rotation");
            if (f != kNoSetting) CSimple__SetAngleZ(this, WrapPi(Rad(f)));
        }
        if (turned) {
            rot.SetRotX(angles.x);
            TurnZ(rot, Z(angles));
            TurnY(rot, Y(angles));
            turned = 0;
        }
        CSimple__ReadTarget(this);
        s = READ_STRING("SurfaceType", "SurfaceType");
        if (s && *s && strcasecmp(s, "none")) CSimple__SetSurfaceTypeByName(this, s, 0);
        // Stiff chains: every link after the first is pulled to its goal by a spring and moved by the wind.
        if (READ_INT("simple_stiffen_chains", "stiffen_chains") == 1 && chains) {
            ModelBoneChain* chain = chains->first;
            while (chain) {
                chain->gravity.Set(0.0f, -9.81f, 0.0f);
                chain->SetMass(0, 1.0f);
                chain->SetControlMask(0, lbl_80407054);
                for (int i = 1; i < chain->Count(); i++) chain->SetControlMask(i, lbl_80407058 | lbl_80407060);
                if (chain->child) chain = (ModelBoneChain*)chain->child;
                else chain = chain->next;
            }
        }

        fn_801E1DFC(gAttrReader);
        Vec3f start;
        start = *(Vec3f*)PropertyStream__ReadVector(gAttrReader, "unsupported_key", "initial_position");
        if (start.x != kNoSetting) {
            pos = start;
        } else {
            v = READ_INT("x_pos_override", "unsupported_key");
            if (v != kNoIntSetting && v) {
                f = READ_FLOAT("x_pos", "");
                if (READ_INT("x_pos_delta", "") == 0) pos.x = f;
                else pos.x += f;
            }
            v = READ_INT("y_pos_override", "unsupported_key");
            if (v != kNoIntSetting && v) {
                f = READ_FLOAT("y_pos", "");
                if (READ_INT("y_pos_delta", "") == 0) SetY(pos, f);
                else AddY(pos, f);
            }
            v = READ_INT("z_pos_override", "unsupported_key");
            if (v != kNoIntSetting && v) {
                f = READ_FLOAT("z_pos", "");
                if (READ_INT("z_pos_delta", "") == 0) SetZ(pos, f);
                else AddZ(pos, f);
            }
        }
        v = READ_INT("billboard", "unsupported_key");
        if (v != kNoIntSetting && v) {
            ts->flags |= kInstanceBillboardY;
            CSimple__SetAngleY(this, 0.0f);
        }
    }
    if (hasAttributes) {
        char* s = READ_STRING("saveGameAttribs", "none");
        U32 kind = SAVE_GAME_RESPAWN;
        if (s && strcasecmp(s, "respawner")) {
            kind = SAVE_GAME_NO_STATE;
            if (!strcasecmp(s, "saveState")) kind = SAVE_GAME_STATE;
        }
        SetSaveKind(this, kind);
    } else {
        SetSaveKind(this, SAVE_GAME_RESPAWN);
    }
    Actor_v20();
    CActor__UpdateSecondaryModels(this, 0.0f);
    ts->UpdateBounds();

    if (visibilitySet != -2) {
        CActor__SetVisibilitySetByIndex(this, visibilitySet);
    } else {
        int useParts = 1;
        char* set = 0;
        if (hasAttributes) {
            char* s = READ_STRING("visibility_set_placement", "unsupported_key");
            if (s && !strcasecmp(s, "world")) useParts = 0;
            set = READ_STRING("visibility_set_specific_set", "unsupported_key");
        }
        lbl_803D6A08.useParts = useParts;
        CActor__SetVisibilitySetByName(this, set);
        lbl_803D6A08.useParts = 0;
    }
    Cast__AddProtagonist(gActorMgr, this);
    onActiveList = 1;
    alwaysOnStage = 0;
    deleteWhenUnlisted = 1;
    if (hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "simple_info");
        if (READ_INT("simple_non_protagonist", "non_protagonist") == 1) CProtagonist__DisableCollision(this);
        if (READ_INT("always_on_stage", "always_on_stage") == 1) alwaysOnStage = 1;
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "animation");
        s = READ_STRING("motion_filename", "motion_filename");
        if (s && *s && strcasecmp(s, "none")) {
            char* script = READ_STRING("script_filename", "script_filename");
            char* subdir = READ_STRING("subdir", "subdir");
            int action = READ_INT("start_action", "start_action");
            PORT_TEMP0(char, oldPath[0x100]);
            GetPath(oldPath);
            LoadContext__SetBasePath(&gDataPath, "environ\\");
            CActor__LoadMotionFrom(this, subdir, s, script, (U16)action, 0, 0xFFFF);
            LoadContext__SetBasePath(&gDataPath, oldPath);
        }
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "bounding_box");
        if (READ_INT("bounding_x_override", "xsize_enable") == 1) CSimple__SetBoxSizeX(this, READ_FLOAT("bounding_x_size", "xsize"));
        if (READ_INT("bounding_y_override", "ysize_enable") == 1) CSimple__SetBoxSizeY(this, READ_FLOAT("bounding_y_size", "ysize"));
        if (READ_INT("bounding_z_override", "zsize_enable") == 1) CSimple__SetBoxSizeZ(this, READ_FLOAT("bounding_z_size", "zsize"));
        if (READ_INT("bounding_tight_xz", "tightxz") == 1) CSimple__TightenBoxXZ(this);
        f = READ_FLOAT("bounding_x_center", "xcenter");
        if (f != kNoSetting) ShiftBox(this, Vec3f(f, 0.0f, 0.0f));
        f = READ_FLOAT("bounding_y_center", "ycenter");
        if (f != kNoSetting) ShiftBox(this, Vec3f(0.0f, f, 0.0f));
        f = READ_FLOAT("bounding_z_center", "zcenter");
        if (f != kNoSetting) ShiftBox(this, Vec3f(0.0f, 0.0f, f));
        const char* keys[3] = { "phase1_enable", "phase2_enable", "phase3_enable" };
        const char* oldKeys[3] = { "Phase 1", "Phase 2", "Phase 3" };
        for (int i = 0; i < 3; i++) {
            int on = 0;
            char* s = READ_STRING(keys[i], oldKeys[i]);
            if (!s || strcmp(s, "False")) on = 1;
            phaseEnabled[i] = on;
        }
    }
    unk_274 = 0;
    unk_278 = 0;
    CSimple__UpdateCollisionMask(this);
    return 1;
}

// Reads the distance up to which it is active, as a level of detail.
void CSimple::Simple_v46()
{
    if (hasAttributes) {
        fn_801E1DF8(gAttrReader, readerArg0, readerArg1);
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "simple_info");
        float range = READ_FLOAT("simple_lod_range", "simple_lod_range");
        if (range == kNoSetting) return;
        if (range == 0.0f) return;
        if (!(range > 5.0f)) activeLOD = 0;
        else if (!(range > 10.0f)) activeLOD = 1;
        else if (!(range > 25.0f)) activeLOD = 2;
        else if (!(range > 51.0f)) activeLOD = 3;
        else activeLOD = 5;
    }
}

extern "C" {
// Loads the AI script that the settings name. Returns 1 when there is none, else the result of the load.
int CSimple__LoadAIScript(CSimple* self, int arg)
{
    fn_801E1DF8(gAttrReader, self->readerArg0, self->readerArg1);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "ai_script");
    char* file = READ_STRING("ai_script_filename", "file");
    if (!file || !*file) return 1;
    return AnimScript__LoadActorThread(self->ts, file, arg);
}

// Starts the AI script.
void CSimple__RunAIScript(CSimple* self) { AnimScript__RunActorThread((char*)self->ts); }

// Gives the AI script its parameters: type, name of the variable and value of each. A parameter without a value is "" or 0.
// Values of the types "env" (an actor), "instance" and "point" are names, the script gets the address of the object.
void CSimple__ReadAIParameters(CSimple* self)
{
    if (!self->ts->threads[TS_THREAD_AI]) return;
    fn_801E1DF8(gAttrReader, self->readerArg0, self->readerArg1);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "ai_script");
    for (int i = 1; i <= kAiParameters; i++) {
        char key[56];
        char oldKey[56];
        sprintf(key, "ai_parameter%d_type", i);
        sprintf(oldKey, "parameter%d_type", i);
        char* type = READ_STRING(key, oldKey);
        if (!type || !*type || strcmp(type, "None") == 0) continue;
        sprintf(key, "ai_parameter%d_name", i);
        sprintf(oldKey, "parameter%d_name", i);
        char* name = READ_STRING(key, oldKey);
        if (!name || !*name) continue;
        sprintf(key, "ai_parameter%d_value", i);
        sprintf(oldKey, "parameter%d_value", i);
        char* value = READ_STRING(key, oldKey);
        if (!value || !*value) {
            if (strcasecmp(type, "string") == 0) SetVarString(self->ts, TS_THREAD_AI, name, "");
            else ts_SetVarInt(self->ts, TS_THREAD_AI, name, 0);
            continue;
        }
        if (strcasecmp(type, "env") == 0) {
            int actor = (int)FindActor(value);
            ts_SetVarInt(self->ts, TS_THREAD_AI, name, actor);
        } else if (strcasecmp(type, "instance") == 0) {
            int instance = (int)FindInstance(&gDataPath, value, 0, 0);
            ts_SetVarInt(self->ts, TS_THREAD_AI, name, instance);
        } else if (strcasecmp(type, "point") == 0) {
            Vec3f* point = FindPoint(&gDataPath, value, 0);
            if (strcmp(value, "dummy") == 0 && !point) {
                if (!lbl_80405F94) lbl_80405F94 = 1;
                lbl_803D5568.Set(10.0f, 10.0f, 0.0f);
                point = &lbl_803D5568;
            }
            if (strcmp(value, "dummy1") == 0 && !point) {
                if (!lbl_80405F98) lbl_80405F98 = 1;
                lbl_803D5578.Set(14.83f, -2.34f, -98.0f);
                point = &lbl_803D5578;
            }
            if (strcmp(value, "dummy2") == 0 && !point) {
                if (!lbl_80405F9C) lbl_80405F9C = 1;
                lbl_803D5588.Set(19.4f, -2.36f, -87.0f);
                point = &lbl_803D5588;
            }
            if (strcmp(value, "dummy3") == 0 && !point) {
                if (!lbl_80405FA0) lbl_80405FA0 = 1;
                lbl_803D5598.Set(34.4f, 7.0f, -85.4f);
                point = &lbl_803D5598;
            }
            ts_SetVarInt(self->ts, TS_THREAD_AI, name, (int)PORT_ADDR(point));
        } else if (strcasecmp(type, "float") == 0) {
            ts_SetVarFloat(self->ts, TS_THREAD_AI, name, (float)atof(value));
        } else if (strcasecmp(type, "int") == 0) {
            ts_SetVarInt(self->ts, TS_THREAD_AI, name, atoi(value));
        } else if (strcasecmp(type, "string") == 0) {
            SetVarString(self->ts, TS_THREAD_AI, name, value);
        }
    }
}

// Reads the target: a named point or instance of the level, and the vertical speed or the height of the way there. Without
// both of these there is no target.
int CSimple__ReadTarget(CSimple* self)
{
    self->hasTarget = 0;
    char* type = READ_STRING("target_type", "target_type");
    if (type && *type) {
        char* name = READ_STRING("target_name", "target_name");
        if (name && *name) {
            if (strcasecmp(type, "point") == 0) {
                Vec3f* point = FindPoint(&gDataPath, name, 0);
                if (point) {
                    self->targetPos = *point;
                    self->hasTarget = 1;
                } else if (strcmp(name, "bearhack") == 0) {
                    self->targetPos.Set(-3.0f, -1.0f, 11.0f);
                    self->hasTarget = 1;
                }
            } else if (strcasecmp(type, "instance") == 0) {
                Instance* instance = FindInstance(&gDataPath, name, 0, 0);
                if (instance) {
                    self->targetPos = instance->mtx.Pos();
                    self->hasTarget = 1;
                }
            }
            self->targetYVel = READ_FLOAT("target_yvel", "target_yvel");
            self->targetPeakHeight = READ_FLOAT("target_peak_height", "target_peak_height");
            if (self->targetYVel == kNoSetting && self->targetPeakHeight == kNoSetting) self->hasTarget = 0;
        }
    }
}
}
