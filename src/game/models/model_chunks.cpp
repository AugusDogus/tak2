// Loads the models of a .dbl file: turns the offsets in models, cloths and bones into pointers, and makes their skeletons.
#include "game/functions.h"
#include "game/files.h"
#include "game/model.h"
#include "game/chain.h"
#include "game/gfx.h"
#include "game/texture.h"

// Chunk types
enum { kChunkMaterials = 0x67, kChunkMirrorTable = 0x101, kChunkMirrorGroups = 0x103 };

// Bits of an item number: set when the item is in the database of the level, not in the same file.
enum { kFromLevel = 0xff000000 };

extern "C" {
extern S32 lbl_8040580C;            // a mirror table is loaded
extern S32 lbl_80405810;            // the mirror groups are loaded

TextureSet* CurrentTextureSet() asm("TextureMgr__GetCurrentSet");
}

// Turns the offset from the object at `base` that the file has in place of the pointer p into the pointer.
#define RELOCATE(p, base) ((p) = (__typeof__(p))((char*)(base) + (int)PORT_ADDR(p)))

static inline DatabaseTable* FindTable(int type, DatabaseChunk* chunk)
{
    return (DatabaseTable*)Database__FindInCurrentFile(type, Database__GetObjectName(chunk), 0);
}

static inline DatabaseTable* FindLevelTable(int type, DatabaseChunk* chunk, LoadContext* level)
{
    return (DatabaseTable*)dblFindSection(type, (const char*)Database__GetObjectName(chunk), level->database, 0);
}

// Loader of the chunks with one model (0x20, 0x21, 0x27).
extern "C" int Database__LoadModel(Model* model, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    DatabaseTable* materials = FindTable(kChunkMaterials, chunk);
    DatabaseTable* levelMaterials = 0;
    LoadContext* level = &gDataPath;
    if (level->database) levelMaterials = FindLevelTable(kChunkMaterials, chunk, level);
    switch (model->type) {
    case kObjectRenderModel:
        Model__Fixup(model, materials, levelMaterials);
        break;
    case kObjectSecondaryModel:
        ClothDef__Fixup((ClothDef*)model, materials, levelMaterials);
        break;
    case kObjectModel10:
    case kObjectModel13:
        break;
    }
    if (model->flags & kModelSkinned) Model__CreateSkeleton(model, Model__GetBoneDefs(model));
    chunk->flags &= ~kChunkDiscard;
    *out = model;
    *size = chunk->size;
    return 1;
}

// Loader of the tables of models (0x22, 0x23, 0x28).
extern "C" int Database__LoadModelTable(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Model* skinned = 0;
    Database__FixupPointerArray(table);
    DatabaseTable* levelMaterials = 0;
    DatabaseTable* materials = FindTable(kChunkMaterials, chunk);
    LoadContext* level = &gDataPath;
    if (level->database) levelMaterials = FindLevelTable(kChunkMaterials, chunk, level);
    for (int i = 0; i < table->count; i++) {
        Model* model = (Model*)dblGetItem(table, i);
        switch (model->type) {
        case kObjectRenderModel:
            Model__Fixup(model, materials, levelMaterials);
            break;
        case kObjectSecondaryModel:
            ClothDef__Fixup((ClothDef*)model, materials, levelMaterials);
            break;
        case kObjectModel10:
        case kObjectModel13:
            break;
        }
        if (model->flags & kModelSkinned) {
            if ((model->flags & kModelSharedSkeleton) == 0) {
                Model__CreateSkeleton(model, Model__GetBoneDefs(model));
                skinned = model;
            } else {
                model->skeleton = skinned->skeleton;
            }
        }
    }
    chunk->flags &= ~kChunkDiscard;
    *out = table;
    *size = chunk->size;
    return 1;
}

// Loader of the mirror table. Only the first one is kept.
extern "C" int Database__LoadChunk257(BoneMirrorTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    char* names = (char*)(table + 1);
    table->names = names;
    table->pairs = (BoneMirrorPair*)(names + table->nameCount * kMirrorNameSize);
    if (lbl_8040580C) {
        chunk->flags |= kChunkDiscard;
        *out = 0;
        *size = 0;
    } else {
        chunk->flags &= ~kChunkDiscard;
        lbl_8040580C = 1;
        *out = table;
        *size = chunk->size;
    }
    return 1;
}

// Loader of the mirror groups. Only the first ones are kept.
extern "C" int Database__LoadChunk259(U32* groups, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    if (lbl_80405810) {
        chunk->flags |= kChunkDiscard;
        *out = 0;
        *size = 0;
    } else {
        chunk->flags &= ~kChunkDiscard;
        lbl_80405810 = 1;
        *out = groups;
        *size = chunk->size;
    }
    return 1;
}

// Makes the skeleton of a model. The file keeps the number of bones in the id of the first one.
extern "C" int Model__CreateSkeleton(Model* model, BoneDef* bones)
{
    int none = 0;
    U32 groups = 0;
    int count = bones->id;
    bones->id = 0;
    if (count <= 0) count = 1;
    Skeleton* skeleton = (Skeleton*)MemAlloc(sizeof(Skeleton), 8);
    skeleton->boneCount = count;
    skeleton->defs = bones;
    skeleton->bones = (Bone*)none;
    skeleton->groups = (BoneGroup*)none;
    skeleton->mirror = (BoneMirrorTable*)Database__FindObjectInLoadedFiles(kChunkMirrorTable, (int)"1000", 0);
    skeleton->mirrorGroups = (U32*)Database__FindObjectInLoadedFiles(kChunkMirrorGroups, (int)"1000", 0);
    skeleton->dirty = none;
    BoneDef__FixupTree(bones, bones, 0, count, &groups);
    int groupCount = BoneGroupMask__GetCount(groups);
    if (groupCount <= 0) groupCount = 1;
    skeleton->groupCount = groupCount;
    model->skeleton = skeleton;
    return 1;
}

// Turns the offsets and the material numbers of a cloth into pointers.
extern "C" void ClothDef__Fixup(ClothDef* cloth, DatabaseTable* materials, DatabaseTable* levelMaterials)
{
    RELOCATE(cloth->verts, cloth);
    RELOCATE(cloth->edges, cloth);
    RELOCATE(cloth->tris, cloth);
    RELOCATE(cloth->links, cloth);
    RELOCATE(cloth->points, cloth);
    RELOCATE(cloth->meshes, cloth);
    RELOCATE(cloth->corners, cloth);
    for (int i = 0; i < cloth->meshCount; i++) {
        int material = (int)PORT_ADDR(cloth->meshes[i].material);
        if (material & kFromLevel) cloth->meshes[i].material = (Material*)dblGetItem(levelMaterials, material);
        else cloth->meshes[i].material = (Material*)dblGetItem(materials, material);
        RELOCATE(cloth->meshes[i].vertices, cloth);
        RELOCATE(cloth->meshes[i].texCoords, cloth);
        RELOCATE(cloth->meshes[i].stripEnds, cloth);
        RELOCATE(cloth->meshes[i].indices, cloth);
    }
    cloth->textures = CurrentTextureSet();
}

// Turns the offsets and the material numbers of a model into pointers, makes the TEV setup of each batch, and records the
// textures with the flags 4 and 0x10 as parts of the model.
extern "C" void Model__Fixup(Model* model, DatabaseTable* materials, DatabaseTable* levelMaterials)
{
    model->unk_5C = 0;
    model->unk_58 = 0;
    model->textures = CurrentTextureSet();
    if (model->vertexCount) {
        RELOCATE(model->batches, model);
        for (ModelBatch* batch = model->batches; batch; batch = batch->next) {
            if (batch->next) RELOCATE(batch->next, batch);
            if ((int)PORT_ADDR(batch->material) & kFromLevel)
                batch->material = (Material*)dblGetItem(levelMaterials, (int)PORT_ADDR(batch->material));
            else
                batch->material = (Material*)dblGetItem(materials, (int)PORT_ADDR(batch->material));
            if ((int)PORT_ADDR(batch->material2) != -1) {
                if ((int)PORT_ADDR(batch->material2) & kFromLevel)
                    batch->material2 = (Material*)dblGetItem(levelMaterials, (int)PORT_ADDR(batch->material2));
                else
                    batch->material2 = (Material*)dblGetItem(materials, (int)PORT_ADDR(batch->material2));
                batch->tev = (TevMaterial*)TevMaterialCache__GetPair((int)gGfxContext, batch->material,
                    (int)PORT_ADDR(batch->material2), 1, model);
            } else {
                batch->tev = (TevMaterial*)TevMaterialCache__Get(gGfxContext, batch->material, 1, (int)model);
                batch->material2 = 0;
            }
            MaterialStage* stage = batch->material->stages;
            for (int i = 0; i < batch->material->count; i++, stage++) {
                S16& texture = (S16&)stage->texture;
                if (TexBind__TestFlags(texture, 4))
                    Database__RegisterRecord(model, kObjectModel, (char*)texture, 0, 0, 0, 0);
                if (TexBind__TestFlags(texture, 0x10))
                    Database__RegisterRecord(model, kObjectModel, (char*)texture, 1, 0, 0, 0);
            }
        }
    } else {
        model->batches = 0;
    }
    RELOCATE(model->positions, model);
    RELOCATE(model->normals, model);
    RELOCATE(model->texCoords, model);
    RELOCATE(model->colorSets, model);
    for (unsigned i = 0; i < model->colorSetCount; i++) RELOCATE(model->colorSets[i], model);
}

// The bones of a skinned model, which follow its texture coordinates.
extern "C" BoneDef* Model__GetBoneDefs(Model* model)
{
    char* end = (char*)model->texCoords + model->texCoordCount * sizeof(Vec2f);
    unsigned bones = (unsigned)end;
    if (model->type == kObjectRenderModel) bones = (bones + 3) & ~3u;
    else bones = (bones + 0xf) & ~0xfu;
    return (BoneDef*)bones;
}

static inline float SwapBytes(float v)
{
    float r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline void SwapBytes(Vec3f& v)
{
    v.x = SwapBytes(v.x);
    v.y = SwapBytes(v.y);
    v.z = SwapBytes(v.z);
}

// Prepares a bone, its children and its next bones: links them to their parent and turns the bone numbers into pointers.
// Adds the bit of each group to `groups`. A box whose values only make sense in the other byte order is swapped; an empty
// one (hi -3.39e38, lo 3.39e38) stays. `count` is not used.
extern "C" void BoneDef__FixupTree(BoneDef* bones, BoneDef* bone, BoneDef* parent, int count, U32* groups)
{
    if (bone->group <= 31) *groups |= 1 << bone->group;
    bone->parent = parent;
    bone->unk_C0 = 0;
    int bad = 0;
    if (Abs(X(bone->box.hi)) > 10000.0f || Abs(Y(bone->box.hi)) > 10000.0f || Abs(Z(bone->box.hi)) > 10000.0f ||
        Abs(X(bone->box.lo)) > 10000.0f || Abs(Y(bone->box.lo)) > 10000.0f || Abs(Z(bone->box.lo)) > 10000.0f)
        bad = 1;
    if (Abs(X(bone->box.hi)) < 0.01f && Abs(Y(bone->box.hi)) < 0.01f && Abs(Z(bone->box.hi)) < 0.01f &&
        Abs(X(bone->box.lo)) < 0.01f && Abs(Y(bone->box.lo)) < 0.01f && Abs(Z(bone->box.lo)) < 0.01f)
        bad = 1;
    if (X(bone->box.hi) == -3.39e38f && Y(bone->box.hi) == -3.39e38f && Z(bone->box.hi) == -3.39e38f &&
        X(bone->box.lo) == 3.39e38f && Y(bone->box.lo) == 3.39e38f && Z(bone->box.lo) == 3.39e38f)
        bad = 0;
    if (bad) {
        Aabb box = bone->box;
        SwapBytes(box.lo);
        Vec3f& hi = box.hi;
        SwapBytes(hi);
        if (Abs(X(box.hi)) < 10000.0f && Abs(Y(box.hi)) < 10000.0f && Abs(Z(box.hi)) < 10000.0f &&
            Abs(X(box.lo)) < 10000.0f && Abs(Y(box.lo)) < 10000.0f && Abs(Z(box.lo)) < 10000.0f)
            bone->box = box;
        if (X(box.hi) == -3.39e38f && Y(box.hi) == -3.39e38f && Z(box.hi) == -3.39e38f &&
            X(box.lo) == 3.39e38f && Y(box.lo) == 3.39e38f && Z(box.lo) == 3.39e38f)
            bone->box = box;
    }
    if (bone->child) {
        bone->child = bones + (int)PORT_ADDR(bone->child);
        BoneDef__FixupTree(bones, bone->child, bone, count, groups);
    }
    if (bone->next) {
        bone->next = bones + (int)PORT_ADDR(bone->next);
        BoneDef__FixupTree(bones, bone->next, parent, count, groups);
    }
}

// Number of bone groups for a mask of the groups in use: the highest one + 1, but 0 when all 32 are used.
extern "C" U16 BoneGroupMask__GetCount(U32 mask)
{
    int gap = 0;
    U16 used = 0;
    U16 count = 0;
    unsigned bits = 32;
    for (U16 i = 0; i < bits; i++) {
        if ((mask & 1) == 0) {
            if (!gap) {
                count = used;
                gap = 1;
            }
        } else {
            used++;
            if (gap) count = i + 1;
        }
        mask >>= 1;
    }
    return count;
}
