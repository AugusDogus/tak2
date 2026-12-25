// Instances of the level file: lookup by id, level of detail, drawing, and the loaders of the chunks 0x60 and 0x209.
#define OWNS_802756BC
#include "game/functions.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/texture.h"
#include "math/geom.h"
#include "math/mtx.h"

// Further bits of Instance::flags
enum {
    kInstanceMirrored = 0x2,        // the other winding is culled
    kInstanceNoFog = 0x40,
    kInstanceFar = 0x200            // uses the other far plane and does not write depth
};

// Model::flags
enum {
    kModelSkinned = 0x40,
    kModelFades = 0x800             // fades between levels of detail
};

// game/light.h calls this flag kLightSet_Unlit, but it says that LightSet__Fill has filled the set.
enum { kLightSet_Filled = 8 };

// The part of the render settings that is used here.
struct LodSettings {
    char unk_00[0x28];
    S32 lods;                       // 0x28, 0: always the first level
    U8 forcedLod;                   // 0x2C, level + 1, 0 for none
};

// Instance::textureAnim in the file is a pair of numbers: the texture, -1 for none, and the time of a frame.
#define FILE_ANIM_TEXTURE(self) OFF(S16, self, 0x90)
#define FILE_ANIM_FRAME_TIME(self) OFF(S16, self, 0x92)

// Keywords of chunk 0x209
enum InstanceKeyword {
    kKeywordInstance = 0,           // instance_index, the instance that the following ones change
    kKeywordEnable = 1,             // texture_transform_enable
    kKeywordU = 2,
    kKeywordUSpeed = 3,
    kKeywordV = 4,
    kKeywordVSpeed = 5,
    kKeywordAngle = 6,
    kKeywordSpin = 7,
    kKeywordEnd = -1
};
struct InstanceKeywordDef {
    GP(const char) name;
    S32 keyword;
};

extern "C" {
extern LodSettings lbl_803D6BE0;
extern Mtx44 lbl_803D6038;          // matrix of a billboard
extern Mtx44 lbl_803D5FF8;          // camera matrix
extern F32 lbl_80406064;            // yaw of the view
extern S32 lbl_803D6A94[];          // number of the frame
extern S32 lbl_804057E8;            // level of detail that is being drawn
extern Skeleton* lbl_804057EC;      // skeleton for the next RenderInstance__AllocInstanceData, instead of a new one
extern S32 lbl_804057F4;            // the hardware lights are off
extern InstanceKeywordDef lbl_803A8CD0[];

int DrawsSilhouette() asm("ProjectedTexture__IsActive");               // the pass that draws everything in one colour
int FirstTextureSet() asm("TextureMgr__GetCurrentSet");
void SetAmbientColor(Vec3f color) asm("HwLight__SetAmbient");

DatabaseTable* FindInstances(int type, const char* name, DatabaseFile* file, int size) asm("dblFindSection");
void* dblGetItem(DatabaseTable* table, int index);
void Database__FixupPointerArray(DatabaseTable* table);
Model* Database__GetReferencedObject(Instance* self, int level);
LightSet* LightSet__Construct(void* self);
void LightSet__Destroy(LightSet* self, int flags);
void LightSet__Fill(LightSet* set, U32 mask);
void LightSet__Update(LightSet* set, Vec3f* pos, U32 mask, int posed);
void LightSet__Apply(LightSet* set, int posed, float scale, float viewDistance);
void LightSet__DebugDraw(LightSet* set, int posed, Vec3f* from, U32 mask);

// Size of the save data of Database__CopyInstanceStates: a word for each instance, rounded up to 16 bytes.
int Database__GetInstanceStateSize()
{
    int size = 0;
    DatabaseTable* table = FindInstances(kChunkInstances, "1000", gLevelDbl[0], 0);
    if (table) size = table->count << 2;
    return size + (((size ^ 15) + 1) & 15);
}

// Saves (save is 1) or restores the first word of each instance of the level: type, state and flags.
void Database__CopyInstanceStates(S32* data, int save)
{
    DatabaseTable* table = FindInstances(kChunkInstances, "1000", gLevelDbl[0], 0);
    S32* to = data;
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            S32* word = (S32*)dblGetItem(table, i);
            if (save) *to++ = *word;
            else *word = *data++;
        }
    }
    Database__GetInstanceStateSize();
}

// Id of an instance of the level, 0 for any other object.
int Database__GetLinkedValueForObject(Instance* object)
{
    DatabaseTable* table = FindInstances(kChunkInstances, "1000", gLevelDbl[0], 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            if (object == dblGetItem(table, i)) return object->id;
        }
    }
    return 0;
}

// Instance of the level with an id, 0 if there is none.
Instance* Database__FindObjectByLinkedValue(int id)
{
    DatabaseTable* table = FindInstances(kChunkInstances, "1000", gLevelDbl[0], 0);
    if (table) {
        for (unsigned i = 0; i < table->count; i++) {
            Instance* instance = (Instance*)dblGetItem(table, i);
            if (id == instance->id) return instance;
        }
    }
    return 0;
}

// Shows an instance.
void Instance__Show_80275DD0(Instance* self) { self->flags &= ~kInstanceHidden; }

// Hides an instance.
void Instance__Hide_80275DE0(Instance* self) { self->flags |= kInstanceHidden; }

// Deletes the light set and clears the data of the levels of detail.
void RenderInstance__ReleaseRuntimeData(Instance* self)
{
    if (self->lights) {
        LightSet__Destroy(self->lights, 3);
        self->lights = 0;
    }
    if (!(self->state & kInstanceEffect)) {
        for (int i = 0; i < 2; i++) {
            if (Database__GetReferencedObject(self, i)) memset(self->lodData[i], 0, sizeof(self->lodData[i]));
        }
    }
}

// What to draw at a distance: the level of detail, its opacity, and the models of this level and the next.
// Two levels blend within Instance::radius of the distance where they change. An instance without levels fades over 5 units
// at its fade distance. Quirk of the original: `models` is not written for an instance with levels of detail.
void RenderInstance__SelectLod(Instance* self, float distance, S32* level, F32* opacity, ModelRef* models)
{
    float lo, hi;
    if (self->flags & kInstanceLods) {
        *opacity = 1.0f;
        if (lbl_803D6BE0.lods == 0) {
            *level = 0;
            return;
        }
        if (lbl_803D6BE0.forcedLod) {
            *level = lbl_803D6BE0.forcedLod - 1;
            while (!self->lods->models[*level]) (*level)--;
            return;
        }
        for (int i = 0; i < 1; i++) {
            hi = self->lods->distance[i] + self->radius;
            if (!(distance >= hi)) {
                *level = i;
                lo = self->lods->distance[i] - self->radius;
                if (!(distance >= lo)) {
                opaque:
                    *opacity = 1.0f;
                    return;
                }
                if (!self->lods->models[i]->ready) goto opaque;
                *opacity = (hi - distance) / (hi - lo);
                return;
            }
        }
        *level = 1;
        *opacity = 1.0f;
        return;
    }
    *level = 0;
    if (Abs(self->fadeDistance) >= 1e-7f) {
        if (self->fadeDistance > 0.0f) {
            lo = self->fadeDistance;
            if (distance < lo) {
                *opacity = 1.0f;
            } else {
                hi = lo + 5.0f;
                if (distance > hi) *opacity = 0.0f;
                else *opacity = (hi - distance) / (hi - lo);
            }
        } else {
            lo = -self->fadeDistance;
            if (!(distance >= lo)) {
                *opacity = 0.0f;
            } else {
                hi = lo + 5.0f;
                if (distance > hi) *opacity = 1.0f;
                else *opacity = 1.0f - (hi - distance) / (hi - lo);
            }
        }
    } else {
        *opacity = 1.0f;
    }
    Model* model = self->model;
    models->lods = 0;
    models->model = model;
}

// The first model of an instance.
Model* Instance__GetModel(Instance* self) { return Database__GetReferencedObject(self, 0); }

// The model of a level of detail. An instance without levels has only level 0.
Model* Database__GetReferencedObject(Instance* self, int level)
{
    if (self->flags & kInstanceLods) {
        LodSet* lods = self->lods;
        return lods->models[level];
    }
    if (level == 0) return self->model;
    return 0;
}

// Tells whether an instance draws a model or a set of levels of detail.
void Database__GetReferenceStorage(Instance* self, ModelRef* out)
{
    int hasLods = self->flags & kInstanceLods;
    if (hasLods) {
        LodSet* lods = self->lods;
        out->model = 0;
        out->lods = lods;
    } else {
        Model* model = self->model;
        out->lods = 0;
        out->model = model;
    }
}

}

static inline void SetElements(Mtx44& m, float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13,
                               float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33)
{
    m.m[0][0] = m00; m.m[0][1] = m01; m.m[0][2] = m02; m.m[0][3] = m03;
    m.m[1][0] = m10; m.m[1][1] = m11; m.m[1][2] = m12; m.m[1][3] = m13;
    m.m[2][0] = m20; m.m[2][1] = m21; m.m[2][2] = m22; m.m[2][3] = m23;
    m.m[3][0] = m30; m.m[3][1] = m31; m.m[3][2] = m32; m.m[3][3] = m33;
}

// Returns the point as well: the code depends on this unused copy.
static inline Vec3f Transform(Vec3f& out, const Vec3f& v, const Mtx44& m)
{
    out.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0],
            v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1],
            v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]);
    return out;
}

extern "C" {

// The matrix with the given axes and position.
void Mtx44__SetAxes(Vec3f* right, Vec3f* up, Vec3f* fwd, Vec3f* pos, Mtx44* out)
{
    SetElements(*out, right->x, right->y, right->z, 0.0f, up->x, up->y, up->z, 0.0f, fwd->x, fwd->y, fwd->z, 0.0f,
                pos->x, pos->y, pos->z, 1.0f);
}

// Puts the matrix of a billboard into lbl_803D6038: turned to the camera, or only about y.
void RenderInstance__UpdateBillboardMatrix(Instance* self)
{
    Vec3f pos, viewPos;
    if (self->flags & kInstanceBillboard) {
        Vec3f unused;               // keeps the place of the others on the stack
        lbl_803D6038 = self->mtx;
        Vec3f right = self->mtx.Pos();
        pos = right;
        Vec3f up, fwd;
        Mtx44 turned;
        Vec3f at = pos;
        Vec3f camera = lbl_803D5FF8.Pos();
        Vec3f worldUp(0.0f, 1.0f, 0.0f);
        fwd = at;
        fwd -= camera;
        NormFast(fwd);
        fwd = -fwd;
        up = worldUp;
        up -= fwd * Dot(worldUp, fwd);
        up.Normalize();
        right = Cross(up, fwd);
        Mtx44__SetAxes(&right, &up, &fwd, &at, &turned);
        lbl_803D6038.SetRot(turned);
    } else {
        pos = self->mtx.Pos();
        Transform(viewPos, pos, lbl_803D5FB8);
        float yaw = lbl_80406064 + Atan2N(-viewPos.x, -viewPos.z);
        lbl_803D6038.SetRotY(yaw);
        lbl_803D6038.Mul(self->mtx, lbl_803D6038);
        lbl_803D6038.SetPos(pos);
    }
}

// Draws an instance with a RenderEffect.
void RenderInstance__DrawModel(Instance* self, float distance, Mtx44* mtx)
{
    if (!DrawsSilhouette()) {
        if (self->state & kInstanceNoZWrite) RenderState__Change(kRenderState_DepthWrite, 0);
        RenderState__Lock(kRenderState_DepthWrite);
        self->effect->Draw(self, mtx, distance);
        RenderState__Unlock(kRenderState_DepthWrite);
    }
}

}

static inline int IsPosed(const Instance* self)
{
    int posed = 0;
    if (self->skeleton && self->skeleton->bones) posed = 1;
    return posed;
}
static inline Vec3f BoxCenter(const Instance* self) { return (self->box.hi + self->box.lo) * 0.5f; }

// Macros, because the registers of RenderInstance__Draw depend on their two blocks.
#define SUBMIT_MODEL(self, model, mtx, level, depthWrite) \
    do { \
        RenderState__Change(kRenderState_DepthWrite, depthWrite); \
        Model__DrawBatches(model, mtx, self->colors[level], self->skeleton); \
    } while (0)
// Draws a model and puts the render states back.
#define DRAW_MODEL(self, model, mtx, level, depthWrite, additive) \
    do { \
        SUBMIT_MODEL(self, model, mtx, level, depthWrite); \
        if (additive) RenderState__Unlock(kRenderState_BlendMode); \
        RenderState__Change(kRenderState_DepthWrite, 1); \
        RenderState__Change(kRenderState_DepthRangeNear, RenderState__FloatToBits(0.0f)); \
        RenderState__Change(kRenderState_DepthRangeFar, RenderState__FloatToBits(1.0f)); \
        RenderState__Change(kRenderState_KonstAlpha1, RenderState__FloatToBits(1.0f)); \
    } while (0)

extern "C" {

// Draws an instance: lights it, fades it with the distance and draws two levels of detail while they blend.
void RenderInstance__Draw(Instance* self, float distance)
{
    lbl_804057E4 = self;
    self->info->drawnFrame = lbl_803D6A94[0];
    RenderState__Change(kRenderState_CullWinding, !(self->flags & kInstanceMirrored));
    float alpha = self->alpha;
    if (alpha == 0.0f) return;
    Mtx44* mtx = &self->mtx;
    RenderState__Change(kRenderState_Fog, !(self->flags & kInstanceNoFog));
    RenderState__Change(kRenderState_FogRange, !(self->flags & kInstanceFar));
    if ((self->flags & kInstanceBillboard) || (self->flags & kInstanceBillboardY)) {
        RenderInstance__UpdateBillboardMatrix(self);
        mtx = &lbl_803D6038;
    }
    int actorLit = 0;
    CActor* actor = 0;
    if (self->info->actor) {
        actor = self->info->actor;
        if (actor->light.source) {
            actorLit = 1;
            CActor__UpdateLight(actor);
            SceneLights__ApplyAmbient(CActor__GetAmbientLight(actor), actor->light.intensity);
        }
    }
    if (lbl_803D617C.IsActive()) {
        if (self->lights && (self->lightMask & 1)) {
            lbl_804057F4 = 0;
            RenderState__Change(kRenderState_Lighting, 1);
            if (!(self->lights->flags & kLightSet_Filled)) LightSet__Fill(self->lights, self->lightMask);
            int posed = IsPosed(self);
            int posedToo = IsPosed(self);
            Vec3f center;
            center = BoxCenter(self);
            LightSet__Update(self->lights, &center, self->lightMask, posed);
            LightSet__Apply(self->lights, posedToo, self->lightScale, distance);
            LightSet__DebugDraw(self->lights, posed, &center, self->lightMask);
            if (actorLit) SetAmbientColor(CActor__GetAmbientLight(actor));
        } else if (!lbl_804057F4) {
            LightMgr__DisableHwLightsFrom(&lbl_803D617C, 0);
            lbl_804057F4 = 1;
        }
    }
    if (self->state & kInstanceEffect) {
        if (self->state & kInstanceNoZWrite) RenderState__Change(kRenderState_DepthWrite, 0);
        RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(self->alpha));
        RenderInstance__DrawModel(self, distance, mtx);
        return;
    }
    S32 firstLevel;
    F32 opacity;
    GP(Model) models[2];
    RenderInstance__SelectLod(self, distance, &firstLevel, &opacity, (ModelRef*)models);
    float drawnAlpha = 0.0f;
    for (int i = opacity < 1.0f; i >= 0; i--) {
        float epsilon = 1e-7f;
        Model* model = models[i];
        int level = firstLevel + i;
        if (model && !(Abs(opacity) < epsilon)) {
            int depthWrite = 1;
            float levelAlpha;
            int fades = (model->flags & kModelFades) != 0;
            if (i != 0) {
                if (fades) {
                    depthWrite = 0;
                    levelAlpha = 1.0f - opacity;
                } else {
                    levelAlpha = 1.0f;
                    RenderState__Change(kRenderState_DepthRangeNear, RenderState__FloatToBits(-1.0f));
                    RenderState__Change(kRenderState_DepthRangeFar, RenderState__FloatToBits(-distance));
                }
            } else {
                levelAlpha = opacity;
                RenderState__Change(kRenderState_DepthRangeNear, RenderState__FloatToBits(0.0f));
                RenderState__Change(kRenderState_DepthRangeFar, RenderState__FloatToBits(-distance));
            }
            if (self->flags & kInstanceFar) depthWrite = 0;
            if (self->state & kInstanceNoZWrite) depthWrite = 0;
            float modelAlpha = alpha * levelAlpha;
            lbl_804057E8 = level;
            int additive = 0;
            RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(modelAlpha));
            drawnAlpha += modelAlpha;
            if ((model->flags & kModelSkinned) && !(self->skeleton && self->skeleton->bones)) return;
            if (!DrawsSilhouette()) {
                if (self->textureAnim) TextureAnim__Apply(self->textureAnim);
                TextureStageState__SelectStage(0);
                MatrixStack__Select(kMatrixStack_Texture);
                if (self->textureAnim && (self->textureAnim->flags & kTextureAnim_HasUv))
                    MatrixStack__Load(TextureAnim__GetMatrix(self->textureAnim));
                else
                    MatrixStack__LoadIdentity();
                if (self->state & kInstanceUnk10) {
                    RenderState__Change(kRenderState_BlendMode, kBlend_Add);
                    additive = 1;
                    RenderState__Lock(kRenderState_BlendMode);
                }
            }
            DRAW_MODEL(self, model, mtx, level, depthWrite, additive);
        }
    }
    if (!(Abs(drawnAlpha) >= 1e-7f)) self->info->drawnFrame = 0;
    if (actorLit) SceneLights__RestoreAmbient();
    lbl_804057E4 = 0;
}

// Prepares an instance of a loaded chunk 0x60: turns its indices and offsets into pointers.
void RenderInstance__Initialize(Instance* self, DatabaseTable* instances, DatabaseTable* models, DatabaseTable* lods)
{
    if (self->flags & kInstanceLods) self->lods = (LodSet*)dblGetItem(lods, (int)self->lods);
    else self->model = (Model*)dblGetItem(models, (int)self->model);
    self->info = (InstanceInfo*)((char*)self + (int)self->info);
    if ((int)self->info->linked == -1) self->info->linked = 0;
    else self->info->linked = (Instance*)dblGetItem(instances, (int)self->info->linked);
    int i;
    for (i = 0; i <= 1; i++) {
        if ((int)self->colors[i] != -1) {
            Model* model = Database__GetReferencedObject(self, i);
            if ((U32)self->colors[i] < model->colorSetCount) self->colors[i] = model->colorSets[(U32)self->colors[i]];
            else self->colors[i] = 0;
        } else {
            self->colors[i] = 0;
        }
    }
    if (FILE_ANIM_TEXTURE(self) == -1 || !FirstTextureSet()) self->textureAnim = 0;
    else self->textureAnim = (TextureAnim*)TextureAnim__CreateForTexture(FirstTextureSet(), (U16)FILE_ANIM_TEXTURE(self), 0, FILE_ANIM_FRAME_TIME(self));
    self->info->unk_00 = 0;
    self->info->unk_10 = 0;
    self->info->actor = 0;
    for (i = 0; i < 2; i++) self->info->unk_04[i] = 0;
    int reflection = (int)Database__FindObjectByType(Database__GetReferencedObject(self, 0), 0, 0, 0, 0, 0, 0, 0);
    if (reflection) ReflectionMgr__AddInstance(self, reflection);
    if ((self->flags & kInstanceBillboard) || (self->flags & kInstanceBillboardY)) {
        // An upright billboard keeps only its scale and position.
        Mtx33 rot;
        Vec3f pos, scale;
        F32 sx, sy, sz, shearXY, shearXZ, shearYZ;
        Matrix__Decompose(&self->mtx, &rot, &pos, &sx, &sy, &sz, &shearXY, &shearXZ, &shearYZ);
        scale.Set(sx, sy, sz);
        Vec3f up;
        up = rot.Row(1);
        if (!(up.y < 0.99f)) {
            self->mtx.SetScale(scale.x, scale.y, scale.z);
            self->mtx.SetPos(pos);
        }
    }
    if (self->lightMask & 1) self->lights = LightSet__Construct(operator new(sizeof(LightSet)));
}

// Gives an instance of a skinned model its own skeleton.
void RenderInstance__AllocInstanceData(Instance* self)
{
    if (!(self->state & kInstanceEffect)) {
        Model* model = Instance__GetModel(self);
        Skeleton* given = lbl_804057EC;
        if (given) {
            self->skeleton = given;
            lbl_804057EC = 0;
        } else if (model->flags & kModelSkinned) {
            Skeleton* skeleton = (Skeleton*)MemAlloc(sizeof(Skeleton), 8);
            *skeleton = *model->skeleton;
            self->skeleton = skeleton;
            Bone* bones = (Bone*)MemAlloc(skeleton->boneCount * sizeof(Bone), 8);
            skeleton->bones = bones;
            Bone__InitTree(bones, bones, 0, skeleton, (int)skeleton->defs, (int)skeleton->defs, 0);
            BoneGroup* groups = (BoneGroup*)MemAlloc(skeleton->groupCount * sizeof(BoneGroup), 8);
            skeleton->groups = groups;
            memset(groups, 0, skeleton->groupCount * sizeof(BoneGroup));
            Bone__AddToGroups(bones, skeleton->groups);
        }
    }
}

// Lets an instance glow: its colour is added to the picture, and it does not write depth.
void Instance__SetHolographic(Instance* self, int enabled)
{
    if (enabled) {
        self->state |= kInstanceUnk10 | kInstanceNoZWrite;
        self->flags |= 0x1400;
    } else {
        self->state &= ~(kInstanceUnk10 | kInstanceNoZWrite);
        self->flags &= ~0x1400;
    }
}

// Loader of chunk 0x60, the instances. The models and levels of detail are in chunks with the same name.
int Database__LoadChunk96(DatabaseTable* table, DatabaseChunk* chunk, GP(DatabaseTable)* out, S32* size)
{
    Database__FixupPointerArray(table);
    int models = Database__FindInCurrentFile(kChunkModels22, Database__GetObjectName(chunk), 0);
    if (!models) {
        models = Database__FindInCurrentFile(kChunkModels23, Database__GetObjectName(chunk), 0);
        if (!models) models = Database__FindInCurrentFile(kChunkModels28, Database__GetObjectName(chunk), 0);
    }
    int lods = Database__FindInCurrentFile(kChunkLodSets, Database__GetObjectName(chunk), 0);
    for (U16 i = 0; i < table->count; i++) {
        Instance* instance = (Instance*)dblGetItem(table, i);
        RenderInstance__Initialize(instance, table, (DatabaseTable*)models, (DatabaseTable*)lods);
        instance->id = IdGenerator__Allocate((char*)&gScriptSystem);
    }
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = chunk->size;
    return 1;
}

}

static inline void SetU(TextureAnim* anim, float v) { anim->u = v; TextureAnim__RefreshUvFlag((char*)anim); }
static inline void SetV(TextureAnim* anim, float v) { anim->v = v; TextureAnim__RefreshUvFlag((char*)anim); }
static inline void SetAngle(TextureAnim* anim, float v) { anim->angle = v; TextureAnim__RefreshUvFlag((char*)anim); }
static inline void SetUSpeed(TextureAnim* anim, float v) { anim->uSpeed = v; TextureAnim__RefreshUvFlag((char*)anim); }
static inline void SetVSpeed(TextureAnim* anim, float v) { anim->vSpeed = v; TextureAnim__RefreshUvFlag((char*)anim); }
static inline void SetSpin(TextureAnim* anim, float v) { anim->spin = v; TextureAnim__RefreshUvFlag((char*)anim); }

extern "C" {

// Loader of chunk 0x209, settings for the instances of the same name: pairs of a keyword and a value, both strings that
// end in 0, then an empty string. Returns 0 at the first error.
int Database__LoadChunk521(const char* text, DatabaseChunk* chunk, GP(char)*, S32*)
{
    DatabaseTable* table = (DatabaseTable*)Database__FindInCurrentFile(kChunkInstances, Database__GetObjectName(chunk), 0);
    if (!table) return 0;
    Instance* instance = 0;
    const char* p = text;
    while (*p) {
        int i;
        for (i = 0;; i++) {
            if (lbl_803A8CD0[i].keyword == kKeywordEnd) break;
            if (!strcmp(lbl_803A8CD0[i].name, p)) break;
        }
        p += strlen(p) + 1;
        if (!instance && lbl_803A8CD0[i].keyword != kKeywordInstance) return 0;
        switch (lbl_803A8CD0[i].keyword) {
        case kKeywordInstance:
            i = atoi(p);
            if (i < 0 || i >= table->count) return 0;
            instance = (Instance*)dblGetItem(table, i);
            break;
        case kKeywordEnable:
            if (!instance->textureAnim) {
                instance->textureAnim = (TextureAnim*)TextureAnim__CreateForSet(FirstTextureSet());
                if (!instance->textureAnim) return 0;
            }
            break;
        case kKeywordU:
            SetU(instance->textureAnim, atof(p));
            break;
        case kKeywordUSpeed:
            SetUSpeed(instance->textureAnim, atof(p));
            break;
        case kKeywordV:
            SetV(instance->textureAnim, atof(p));
            break;
        case kKeywordVSpeed:
            SetVSpeed(instance->textureAnim, atof(p));
            break;
        case kKeywordAngle:
            SetAngle(instance->textureAnim, atof(p));
            break;
        case kKeywordSpin:
            SetSpin(instance->textureAnim, atof(p));
            break;
        default:
            break;
        }
        p += strlen(p) + 1;
    }
    return 1;
}

}
