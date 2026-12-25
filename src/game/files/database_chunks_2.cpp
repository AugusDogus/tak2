// Loaders of the .dbl chunks that need little work, and the fix-up of their records: partition volumes, sets of levels of
// detail, particle libraries, sounds, paths. Also the bones of a posed skeleton, and the scene tree.
#define OWNS_8028201C
#include "game/functions.h"
#include "game/files.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/particle.h"
#include "game/texture.h"

// Chunk types that game/files.h lacks
enum {
    kChunkInstanceGroups = 0x61,
    kChunk63 = 0x63,
    kChunkEmitterDefs = 0x64,
    kChunkParticles = 0x65,
    kChunkSwooshes = 0x6A,
    kChunkSwooshGenerators = 0x6C,
    kChunkEmitters = 0x90,
    kChunkInstanceItems = 0x205,
    kChunkItems206 = 0x206,
    kChunkItems207 = 0x207,
    kChunkItems208 = 0x208
};

// Bits of SceneNode::flags and PartitionVolume::flags
enum { kNodeHidden = 0x40000000 };
enum { kVolumeActive = 2, kVolumeLoaded = 4 };

// Node of a scene tree, only what the partitions need (all of it: world/scene_tree.cpp).
struct SceneNode {
    GP(void) item;
    GP(SceneNode) child;            // 0x04
    GP(SceneNode) next;             // 0x08
    GP(SceneNode) parent;           // 0x0C
    GP(SceneNode) nextDrawn;        // 0x10
    U32 flags;                      // 0x14
};

// All of a PartitionVolume (game/files.h): a box of the level with the part of the scene tree that is shown while the
// camera is in it or in a neighbour.
struct LevelVolume {
    struct Neighbour {
        union {
            S32 index;              // in the file
            GP(LevelVolume) volume;
        };
        S32 unk_04;
    };
    Aabb bounds;                    // 0x00
    char unk_018[0x20];
    GP(ObbShape) box;               // 0x38, made by PartitionVolume__Fixup
    Vec3f half;                     // 0x3C, size of the box
    char unk_048[0xC];
    Mtx33 rot;                      // 0x54
    Vec3f pos;                      // 0x78
    U32 flags;                      // 0x84
    union {
        U32 nodeIndex;              // 0x88, in the file: which child of the root
        GP(SceneNode) node;
    };
    S32 fileNumber;                 // 0x8C, of the Partition, -1 when it is a part of the level file
    U32 neighbourCount;             // 0x90
    Neighbour neighbours[1];        // 0x94
};
OFFSET_CHECK(LevelVolume, box, 0x38);
OFFSET_CHECK(LevelVolume, rot, 0x54);
OFFSET_CHECK(LevelVolume, flags, 0x84);
OFFSET_CHECK(LevelVolume, neighbours, 0x94);

// Record of a kChunkInstanceGroups table: two lists of instances. The file has the item numbers of all lists behind the
// last record.
struct InstanceGroup {
    char unk_00[0x28];
    U16 count;                      // 0x28
    U16 count2;                     // 0x2A
    GP(GP(Instance)) instances;     // 0x2C
    S32 unk_30;
    GP(GP(Instance)) instances2;    // 0x34
    S32 unk_38;
    U8 unk_3C;
};
OFFSET_CHECK(InstanceGroup, instances2, 0x34);

// Record of a kChunkInstanceItems table.
struct InstanceItem {
    GP(void) instance;
    U32 type;                       // 0x04
    GP(void) item;                  // 0x08, an item number for the types 0x100, 0x400 and 0x800
};

// Texture numbers of particles and swooshes with a special meaning
enum {
    kTextureScreen = 0xFFFC,        // copy of the back buffer
    kTextureNone = 0xFFFD,
    kTextureFramebuffer = 0xFFFE,
    kTextureDefault = 0xFFFF
};

extern "C" {
void Database__FixupChunk98Element(LodSet* set, DatabaseTable* models);
void Database__FixupChunk97Element(InstanceGroup* group, DatabaseTable* instances, GP(char)* lists);
void ParticleLibrary__ResolveDefs(ParticleEffectDef* effect, DatabaseTable* particles);
void ParticleDef__Fixup(ParticleDef* def);
void SwooshDef__Fixup(SwooshDef* def);
void SceneTree__Relocate(SceneNode* node);

ObbShape* ObbShape_Construct(void* self, Mtx33* rot, Vec3f* pos, Vec3f* half) asm("OrientedBox__Construct");
S16 ScreenTexture(int, int, F32) asm("TextureMgr__GetScreenTexture");
TextureSet* CurrentTextureSet() asm("TextureMgr__GetCurrentSet");
}

static inline DatabaseTable* FindTable(int type, DatabaseChunk* chunk)
{
    return (DatabaseTable*)Database__FindInCurrentFile(type, Database__GetObjectName(chunk), 0);
}

// Result of a loader that leaves the data in the file buffer.
static inline int Result(void* data, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    *out = data;
    *size = chunk->size;
    return 1;
}
static inline int Keep(void* data, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    chunk->flags &= ~kChunkDiscard;
    return Result(data, chunk, out, size);
}

// Turns the numbers in a volume into pointers and makes its box. `root` is the scene tree of the file.
extern "C" int PartitionVolume__Fixup(LevelVolume* self, SceneNode* root, DatabaseTable* volumes)
{
    unsigned i;
    unsigned index = self->nodeIndex;
    SceneNode* node = root->child;
    for (i = 0; i < index; i++) node = node->next;
    self->node = node;
    for (i = 0; i < self->neighbourCount; i++)
        self->neighbours[i].volume = (LevelVolume*)dblGetItem(volumes, self->neighbours[i].index);
    self->box = ObbShape_Construct(Heap_New(sizeof(ObbShape)), &self->rot, &self->pos, &self->half);
    if (self->fileNumber == -1) self->flags |= kVolumeLoaded;
    else self->flags &= ~kVolumeLoaded;
    return 1;
}

// Shows or hides the part of the scene in the volume, and asks for its file when it has one.
extern "C" void PartitionVolume__SetActive(LevelVolume* self, int active)
{
    if (active != (int)((self->flags >> 1) & 1)) {
        SceneNode* node = self->node;
        if (active) node->flags &= ~kNodeHidden;
        else node->flags |= kNodeHidden;
        if (active) {
            self->flags |= kVolumeActive;
            if (self->fileNumber != -1) PartitionMgr__RequestPartition(&gDataPath, (int)self);
        } else {
            self->flags &= ~kVolumeActive;
        }
    }
}

// Draws the box of the volume unless it is a huge one.
extern "C" void PartitionVolume__DebugDrawBox(LevelVolume* self, int color)
{
    ObbShape* box = self->box;
    if (box->radius < 10000.0f) OrientedBox__DebugDraw(box, color);
}

// Loader of the sets of levels of detail (kChunkLodSets).
extern "C" int Database__LoadChunk98(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    DatabaseTable* models = FindTable(kChunkModels22, chunk);
    if (!models) models = FindTable(kChunkModels23, chunk);
    for (U16 i = 0; i < table->count; i++) Database__FixupChunk98Element((LodSet*)dblGetItem(table, i), models);
    return Keep(table, chunk, out, size);
}

// Turns the model numbers of a set into pointers. There is no model after the distance 1e7.
extern "C" void Database__FixupChunk98Element(LodSet* set, DatabaseTable* models)
{
    float unlimited = 10000000.0f;
    int last = 0;
    for (int i = 0; i < 2; i++) {
        if (last) set->models[i] = 0;
        else set->models[i] = (Model*)dblGetItem(models, (int)PORT_ADDR(set->models[i]));
        if (set->distance[i] == unlimited) last = 1;
    }
}

// Loader of the instance groups (kChunkInstanceGroups).
extern "C" int Database__LoadChunk97(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    if (chunk->flags & kChunkDiscard) {
        *out = 0;
        *size = 0;
        return 1;
    }
    unsigned i = 0;
    DatabaseTable* instances = FindTable(kChunkInstances, chunk);
    GP(char) lists = (char*)dblGetItem(table, table->count);
    while (i < table->count) Database__FixupChunk97Element((InstanceGroup*)dblGetItem(table, i++), instances, &lists);
    return Keep(table, chunk, out, size);
}

// Takes the lists of a group from *lists, and turns their item numbers into pointers.
extern "C" void Database__FixupChunk97Element(InstanceGroup* group, DatabaseTable* instances, GP(char)* lists)
{
    group->unk_3C = 0;
    U16 count = group->count;
    if (count) {
        group->instances = (GP(Instance)*)*lists;
        *lists = *lists + count * sizeof(GP(Instance));
        for (int i = 0; i < group->count; i++)
            group->instances[i] = (Instance*)dblGetItem(instances, (int)PORT_ADDR(group->instances[i]));
    } else {
        group->instances = 0;
    }
    group->unk_30 = 0;
    U16 count2 = group->count2;
    if (count2) {
        group->instances2 = (GP(Instance)*)*lists;
        *lists = *lists + count2 * sizeof(GP(Instance));
        for (int i = 0; i < group->count2; i++)
            group->instances2[i] = (Instance*)dblGetItem(instances, (int)PORT_ADDR(group->instances2[i]));
    } else {
        group->instances2 = 0;
    }
    group->unk_38 = 0;
}

// Loader of the paths (kChunkPaths).
extern "C" int Database__LoadPaths(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the chunk type 0x210.
extern "C" int Database__LoadChunk528(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the named points (kChunkNamedPoints).
extern "C" int Database__LoadNamedPoints(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the environment sounds (0x600).
extern "C" int Database__LoadEnvSounds(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Result(table, chunk, out, size);
}

// Loader of the zones of the environment sounds (0x601).
extern "C" int Database__LoadEnvZones(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Result(table, chunk, out, size);
}

// Loader of the lamp glows (0x608).
extern "C" int Database__LoadLightGlows(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Result(table, chunk, out, size);
}

// Loader of the water surfaces (0x610).
extern "C" int Database__LoadWaterSurfaces(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Result(table, chunk, out, size);
}

// Loader of the chunk type 0x63.
extern "C" int Database__LoadChunk99(void* data, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    return Keep(data, chunk, out, size);
}

// Loader of the particle effects (kChunkParticleDefs).
extern "C" int Database__LoadChunk102(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    DatabaseTable* particles = FindTable(kChunkParticles, chunk);
    for (U16 i = 0; i < table->count; i++)
        ParticleLibrary__ResolveDefs((ParticleEffectDef*)dblGetItem(table, i), particles);
    return Keep(table, chunk, out, size);
}

// Turns the particle numbers of an effect into pointers.
extern "C" void ParticleLibrary__ResolveDefs(ParticleEffectDef* effect, DatabaseTable* particles)
{
    ParticleEffectDef::Item* item = effect->items;
    for (int i = 0; i < effect->count; i++) {
        if (!(item->flags & 2)) item->particle = (ParticleDef*)dblGetItem(particles, (int)PORT_ADDR(item->particle));
        item++;
    }
}

// Loader of the particles (kChunkParticles).
extern "C" int ParticleLibrary__LoadParticleDefs(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    for (U16 i = 0; i < table->count; i++) ParticleDef__Fixup((ParticleDef*)dblGetItem(table, i));
    return Keep(table, chunk, out, size);
}

// Loader of the swooshes (kChunkSwooshes).
extern "C" int ParticleLibrary__LoadSwooshDefs(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    for (U16 i = 0; i < table->count; i++) SwooshDef__Fixup((SwooshDef*)dblGetItem(table, i));
    return Keep(table, chunk, out, size);
}

// Loader of the swoosh generators (kChunkSwooshGenerators).
extern "C" int ParticleLibrary__LoadSwooshGeneratorDefs(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Prepares a particle: turns the numbers of its textures into texture ids, sets normal gravity with the flag 8, and puts
// the factor 3 into the inner points of its cubic curves.
extern "C" void ParticleDef__Fixup(ParticleDef* def)
{
    S16 id;
    switch (def->firstTexture) {
    case kTextureFramebuffer:
        id = TextureMgr__GetFramebufferTextureId();
        if (id == 0) id = TextureMgr__GetDefaultTexture();
        def->firstTexture = id;
        def->lastTexture = id;
        break;
    case kTextureNone:
        id = fn_802B7ED0();
        if (id == 0) id = TextureMgr__GetDefaultTexture();
        def->firstTexture = id;
        def->lastTexture = id;
        break;
    case kTextureScreen:
        id = ScreenTexture(0, 0, 1.0f);
        if (id == 0) id = TextureMgr__GetDefaultTexture();
        def->firstTexture = id;
        def->lastTexture = id;
        break;
    case kTextureDefault:
        def->firstTexture = TextureMgr__GetDefaultTexture();
        def->lastTexture = TextureMgr__GetDefaultTexture();
        break;
    default:
        def->firstTexture = TextureSet__GetTexture(CurrentTextureSet(), def->firstTexture);
        def->lastTexture = TextureSet__GetTexture(CurrentTextureSet(), def->lastTexture);
        break;
    }
    if (def->flags & 8) def->gravity = -9.8f;
    for (int i = 0; i < kCurveCount; i++) {
        ParticleCurve::Knot* second = &def->curves[i].mid[1];
        if (def->curves[i].type == ParticleCurve::kCubic) {
            second[-1].value *= 3.0f;
            second[0].value *= 3.0f;
        }
    }
}

// Turns the numbers of the first and the last texture of a swoosh into texture ids.
extern "C" void SwooshDef__Fixup(SwooshDef* def)
{
    S16 id;
    switch (def->texture) {
    case kTextureFramebuffer:
        id = TextureMgr__GetFramebufferTextureId();
        if (id == 0) id = TextureMgr__GetDefaultTexture();
        def->texture = id;
        OFF(U16, def, 0x08) = id;
        break;
    case kTextureNone:
        id = fn_802B7ED0();
        if (id == 0) id = TextureMgr__GetDefaultTexture();
        def->texture = id;
        OFF(U16, def, 0x08) = id;
        break;
    case kTextureScreen:
        id = ScreenTexture(0, 0, 1.0f);
        if (id == 0) id = TextureMgr__GetDefaultTexture();
        def->texture = id;
        OFF(U16, def, 0x08) = id;
        break;
    case kTextureDefault:
        def->texture = TextureMgr__GetDefaultTexture();
        OFF(U16, def, 0x08) = TextureMgr__GetDefaultTexture();
        break;
    default:
        def->texture = TextureSet__GetTexture(CurrentTextureSet(), def->texture);
        OFF(U16, def, 0x08) = TextureSet__GetTexture(CurrentTextureSet(), OFF(U16, def, 0x08));
        break;
    }
}

// Loader of the emitter definitions (kChunkEmitterDefs).
extern "C" int ParticleLibrary__LoadEmitterDefs(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the chunk type 0x206.
extern "C" int Database__LoadChunk518(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the chunk type 0x207.
extern "C" int Database__LoadChunk519(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the chunk type 0x208.
extern "C" int Database__LoadChunk520(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the chunk type 0x205: turns the instance and item numbers of its records into pointers. The tables 0x207 and
// 0x208 are looked up but not used.
extern "C" int Database__LoadChunk517(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    U16 i = 0;
    Database__FixupPointerArray(table);
    DatabaseTable* instances = FindTable(kChunkInstances, chunk);
    DatabaseTable* items = FindTable(kChunkItems206, chunk);
    FindTable(kChunkItems207, chunk);
    FindTable(kChunkItems208, chunk);
    for (; i < table->count; i++) {
        InstanceItem* record = (InstanceItem*)dblGetItem(table, i);
        record->instance = dblGetItem(instances, (int)PORT_ADDR(record->instance));
        switch (record->type) {
        case 0x100:
            record->item = dblGetItem(items, (int)PORT_ADDR(record->item));
            break;
        case 0x400:
            record->item = dblGetItem(items, (int)PORT_ADDR(record->item));
            break;
        case 0x800:
            record->item = dblGetItem(items, (int)PORT_ADDR(record->item));
            break;
        default:
            break;
        }
    }
    return Keep(table, chunk, out, size);
}

// Loader of the emitters of a level (kChunkEmitters).
extern "C" int Database__LoadLevelEmitters(DatabaseTable* table, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    Database__FixupPointerArray(table);
    return Keep(table, chunk, out, size);
}

// Loader of the chunk type 0x91.
extern "C" int Database__LoadChunk145(void* data, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    return Keep(data, chunk, out, size);
}

// Sets up a bone of a skeleton in the rest pose, then its children and its next bones. The bones have the order of the
// definitions; `parentDef` is not used.
extern "C" void Bone__InitTree(Bone* bones, Bone* bone, Bone* parent, Skeleton* skeleton, BoneDef* defs, BoneDef* def,
                            BoneDef* parentDef)
{
    bone->world.SetIdentity();
    bone->local.SetIdentity();
    bone->flags |= kBoneIdentity;
    bone->b.scale = 32;
    bone->flags &= ~kBoneDirty;
    bone->b.moveScale = 0;
    if (def->id == 0) bone->flags |= kBoneNoRest;
    else bone->flags &= ~kBoneNoRest;
    bone->b.id = def->id;
    bone->def = def;
    bone->skeleton = skeleton;
    bone->parent = parent;
    bone->nextInGroup = 0;
    bone->child = 0;
    bone->next = 0;
    bone->track = 0;
    if (def->child) {
        bone->child = &bones[def->child - defs];
        Bone__InitTree(bones, bone->child, bone, skeleton, defs, def->child, def);
    }
    if (def->next) {
        bone->next = &bones[def->next - defs];
        Bone__InitTree(bones, bone->next, parent, skeleton, defs, def->next, parentDef);
    }
}

// Appends a bone, its children and its next bones to the lists of their groups.
extern "C" void Bone__AddToGroups(Bone* bone, BoneGroup* groups)
{
    unsigned id = bone->def->group;
    if (id <= 31) {
        BoneGroup* group = (BoneGroup*)(id * sizeof(BoneGroup) + (long)groups);  // &groups[id] adds in the other order
        Bone* last = group->first;
        if (!last) {
            group->first = bone;
        } else {
            for (; last; last = last->nextInGroup) {
                if (!last->nextInGroup) {
                    last->nextInGroup = bone;
                    break;
                }
            }
        }
    }
    if (bone->child) Bone__AddToGroups(bone->child, groups);
    if (bone->next) Bone__AddToGroups(bone->next, groups);
}

// Loader of the scene tree (kChunkSceneTree). The data starts with the root.
extern "C" int SceneTree__LoadChunk(SceneNode* root, DatabaseChunk* chunk, GP(void)* out, S32* size)
{
    DatabaseTable* instances = FindTable(kChunkInstances, chunk);
    SceneTree__SetRelocationBase((int)root, (int)root, (int)instances);
    SceneTree__Relocate(root);
    return Keep(root, chunk, out, size);
}
