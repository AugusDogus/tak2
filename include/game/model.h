#ifndef GAME_MODEL_H
#define GAME_MODEL_H
// Models, skeletons, the instances that are placed in the world, and what is attached to their bones.
#include "port/types.h"
#include "game/array.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/geom.h"

class CActor;
struct AnimationTrack;
struct AnimationTable;
struct AnimMixer;
struct AnimMixerEntry;
struct Instance;
struct LightSet;                    // the lights chosen for an instance, 0x54 bytes
struct Material;
struct Emitter;
struct Skeleton;
struct TevMaterial;
class TextureAnim;
struct TextureSet;

// Types of the objects in a model file, the first byte of each.
enum {
    kObjectModel10 = 0x10,          // skipped by the loader, as kObjectModel13
    kObjectSecondaryModel = 0x11,   // a ClothDef
    kObjectModel13 = 0x13,
    kObjectRenderModel = 0x15       // a Model
};

// A bone as the model file defines it. The matrices take row vectors.
struct BoneDef {
    Mtx44 bind;                     // 0x00
    Mtx44 inverseBind;              // 0x40
    GP(BoneDef) child;              // 0x80
    GP(BoneDef) next;               // 0x84
    char unk_88[0xC];
    Vec3f start;                    // 0x94
    Vec3f end;                      // 0xA0
    F32 length;                     // 0xAC
    char name[0x10];                // 0xB0
    S32 unk_C0;                     // 0 after loading
    GP(BoneDef) parent;             // 0xC4
    U8 group;                       // 0xC8: bone group for the animation channels
    U8 id;                          // 0xC9
    // Bones that follow the rotation of one or two others (Bone__UpdateFollow).
    U8 followEuler;                 // 0xCA
    U8 followPercent[3];            // 0xCB
    U8 followBone[2];               // 0xCE
    Aabb box;                       // 0xD0
    char unk_E8[8];
};
SIZE_CHECK(BoneDef, 0xF0);
OFFSET_CHECK(BoneDef, start, 0x94);
OFFSET_CHECK(BoneDef, name, 0xB0);
OFFSET_CHECK(BoneDef, group, 0xC8);
OFFSET_CHECK(BoneDef, box, 0xD0);

// Bone::flags
enum {
    kBoneDirty = 0x800000,          // world is out of date
    kBoneIdentity = 0x400000,       // local is the identity
    kBoneNoRest = 0x200000          // does not blend back to the rest pose; set for bone 0
};
enum { kBoneFullScale = 0x20 };     // Bone::b.scale of a bone in its normal size

// A bone of a posed skeleton.
struct Bone {
    Mtx44 world;                    // 0x00: bind space to posed model space
    Mtx44 local;                    // 0x40: movement given by the animation
    Mtx44 bind;                     // 0x80: rest pose of the current animation
    GP(Bone) parent;                // 0xC0
    GP(Bone) nextInGroup;           // 0xC4
    GP(Bone) child;                 // 0xC8
    GP(Bone) next;                  // 0xCC
    GP(Skeleton) skeleton;          // 0xD0
    GP(AnimationTrack) track;       // 0xD4
    GP(BoneDef) def;                // 0xD8
    union {
        U32 flags;                  // 0xDC
        struct {
            U8 scale;               // 0xDC: in 1/32, 0 hides the bone
            U8 state;               // 0xDD: the kBone bits
            U8 id;                  // 0xDE
            S8 moveScale;           // 0xDF: scales the movement of the animation, in 1/128; 0 for no scaling
        } b;
        struct {
            U32 : 10;
            U32 noRest : 1;         // kBoneNoRest
            U32 : 21;
        } bits;
        U8 bytes[4];
    };
};
SIZE_CHECK(Bone, 0xE0);
OFFSET_CHECK(Bone, parent, 0xC0);
OFFSET_CHECK(Bone, def, 0xD8);
OFFSET_CHECK(Bone, flags, 0xDC);

// A bone that the game turns by itself, such as the head of a plantman or the seat of a rider (name from the script functions).
struct ControlSurface {
    GP(Bone) bone;                  // 0 when the skeleton has no bone of that name
    Mtx44 rest;                     // 0x04: place of the bone in the space of its parent when it was bound

    ControlSurface(const char* boneName, Skeleton* skeleton);
    ~ControlSurface();
    void BindBone(const char* boneName, Skeleton* skeleton);
    void SetAngle(float angle);
};
SIZE_CHECK(ControlSurface, 0x44);

// The bones that one animation channel moves, linked by nextInGroup.
struct BoneGroup {
    U32 boundAnimation;             // Animation* whose tracks are bound, bit 0 set when mirrored
    GP(Bone) first;
};
SIZE_CHECK(BoneGroup, 0x8);

// Pairs of names that are exchanged when an animation is mirrored. In the file the names and the pairs follow the table.
struct BoneMirrorPair {
    char left[0x10];
    char right[0x10];
};
enum { kMirrorNameSize = 17 };      // bytes of each of BoneMirrorTable::names
struct BoneMirrorTable {
    U16 nameCount;
    U16 count;                      // of the pairs
    GP(char) names;                 // 0x04
    GP(BoneMirrorPair) pairs;       // 0x08
};
SIZE_CHECK(BoneMirrorTable, 0xC);

// A skeleton. The model file holds one without bones; each instance gets a copy with its own.
struct Skeleton {
    U16 boneCount;
    U16 groupCount;
    GP(BoneDef) defs;
    GP(BoneMirrorTable) mirror;
    GP(U32) mirrorGroups;           // 0x0C: the group on the other side, for each of 32 groups
    GP(Bone) bones;                 // 0x10
    GP(BoneGroup) groups;           // 0x14
    S32 dirty;                      // 0x18
};
SIZE_CHECK(Skeleton, 0x1C);

// ModelBatch::flags
enum {
    kBatchTwoSided = 0x2,
    kBatchShadow = 0x20,            // casts a shadow
    kBatchNoDepthWrite = 0x40
};

// Part of a render model that is drawn with one material: a display list.
struct ModelBatch {
    GP(ModelBatch) next;
    GP(Material) material;          // the materials are item numbers in the file
    GP(Material) material2;         // 0x08: 0 for none, -1 in the file
    GP(TevMaterial) tev;            // 0x0C
    S32 size;                       // 0x10
    char unk_14[2];
    U16 triangleCount;              // 0x16
    U8 unk_18;
    U8 flags;                       // 0x19
    char unk_1A[6];
    U8 displayList[1];              // 0x20
};
OFFSET_CHECK(ModelBatch, displayList, 0x20);

// Model::flags
enum {
    kModelSharedSkeleton = 0x1,     // uses the skeleton of the last model before it that has its own
    kModelTransparent = 0x2,        // its instances get kInstanceTransparent
    kModelDepthWrite = 0x8,         // the batches choose whether they write depth
    kModelColors = 0x10,            // has vertex colours
    kModelSkinned = 0x40,
    kModelLit = 0x100,
    kModelColors32 = 0x400,         // vertex colours of 4 bytes instead of 2
    kModelFades = 0x800,            // fades between levels of detail
    kModelEnvironmentMap = 0x2000,
    kModelShadow = 0x4000           // has batches that cast a shadow
};

// A model as it is in the file (sections 0x20 to 0x28).
struct Model {
    U8 type;
    U8 unk_01;
    U16 flags;                      // kModel bits
    Vec3f center;                   // 0x04
    F32 radius;                     // 0x10
    Aabb box;                       // 0x14
    GP(Skeleton) skeleton;          // 0x2C
    char name[0x20];                // 0x30
    char unk_50[4];
    GP(void) positions;             // 0x54: 12 bytes each
    S32 unk_58;                     // 0 after loading, as unk_5C
    S32 unk_5C;
    char unk_60[4];
    GP(TextureSet) textures;        // 0x64
    char unk_68[8];
    S32 ready;                      // 0x70
    S32 vertexCount;                // 0x74
    GP(ModelBatch) batches;         // 0x78
    char unk_7C[0xC];
    GP(void) normals;               // 0x88: 3 bytes each
    S32 texCoordCount;              // 0x8C
    GP(void) texCoords;             // 0x90: 8 bytes each
    char unk_94[4];
    U32 colorSetCount;              // 0x98
    GP(GP(void)) colorSets;         // 0x9C

    Sphere& Bounds() { return *(Sphere*)&center; }
};
OFFSET_CHECK(Model, box, 0x14);
OFFSET_CHECK(Model, name, 0x30);
OFFSET_CHECK(Model, textures, 0x64);
OFFSET_CHECK(Model, batches, 0x78);
OFFSET_CHECK(Model, colorSets, 0x9C);

// Two levels of detail and the distances up to which they are used. Beyond the last one the game reads
// models[2], which overlaps the first distance.
struct LodSet {
    GP(Model) models[2];
    F32 distance[2];
};
SIZE_CHECK(LodSet, 0x10);

// What a file gives for an object: a model or a set of levels of detail.
struct ModelRef {
    GP(Model) model;
    GP(LodSet) lods;
};
SIZE_CHECK(ModelRef, 0x8);

// Root of the things an instance can draw instead of a model (name descriptive).
struct RenderEffect {
    virtual ~RenderEffect();                                            // slot 0
    virtual void Draw(Instance* inst, Mtx44* mtx, float distance) = 0;  // slot 1, vtable +0x10
    virtual void GetName(Instance* inst);                               // slot 2, vtable +0x18
    virtual void UpdateBounds(Instance* inst) = 0;                      // slot 3, vtable +0x20
    virtual void UpdateBoundsScaled(Instance* inst, float scale) = 0;   // slot 4, vtable +0x28
    virtual void InitBounds(Instance* inst) = 0;                        // slot 5, vtable +0x30
    virtual Aabb* GetBox() = 0;                                         // slot 6, vtable +0x38
};
SIZE_CHECK(RenderEffect, 0x4);

// The part of an instance that is not needed for drawing.
struct InstanceInfo {
    S32 unk_00;
    S32 unk_04[2];
    S32 drawnFrame;                 // 0x0C: number of the frame in which it was drawn last
    S32 unk_10;
    GP(Instance) linked;            // 0x14: another instance of the same file
    GP(CActor) actor;               // 0x18
    S32 unk_1C;
    char name[0x20];                // 0x20
};
SIZE_CHECK(InstanceInfo, 0x40);
OFFSET_CHECK(InstanceInfo, actor, 0x18);

// Instance::state
enum {
    kInstanceNoZWrite = 0x02,
    kInstanceAdditive = 0x10,       // its colour is added to the picture
    kInstanceEffect = 0x20,         // draws a RenderEffect
    kInstanceNoReceiveShadows = 0x80
};

// Instance::flags
enum {
    kInstanceHidden = 0x1,
    kInstanceMirrored = 0x2,        // the other winding is culled
    kInstanceLods = 0x4,            // draws a LodSet
    kInstanceTransparent = 0x8,     // drawn after the others, sorted by distance
    kInstanceBillboard = 0x10,      // turns to the camera
    kInstanceNoFog = 0x40,
    kInstanceUnlit = 0x80,          // takes no light even if its model is lit
    kInstanceSky = 0x200,           // drawn without a far plane and without writing depth
    kInstanceLate = 0x400,          // drawn after the transparent ones
    kInstanceSliceMask = 0x7000,    // 1 + the number of the slice in which it is drawn, 0 to sort by distance
    kInstanceSliceShift = 12,
    kInstanceBillboardY = 0x8000    // turns to the camera about y only
};
enum { kInstanceOverOverlay = 0x1 };    // Instance::flags2: drawn over the overlay of the scene

// Instance::lightMask
enum {
    kLightMask_Lit = 0x1,
    kLightMask_Ambient = 0x2,
    kLightMask_Directional = 0x4,
    kLightMask_Point = 0x8
};

// Something placed in the world (name from the script functions). The database loads arrays of them; ts_Actor extends one.
struct Instance {
    U8 type;
    U8 state;
    U16 flags;
    GP(void) colors[2];             // 0x04: vertex colours for each level of detail
    GP(Skeleton) skeleton;          // 0x0C
    Mtx44 mtx;                      // 0x10
    Vec3f center;                   // 0x50
    F32 radius;                     // 0x5C
    Aabb box;                       // 0x60
    union {
        GP(Model) model;            // 0x78
        GP(LodSet) lods;            // with kInstanceLods
        GP(RenderEffect) effect;    // with kInstanceEffect
    };
    S32 lodData[2][2];              // 0x7C: cleared by RenderInstance__ReleaseRuntimeData
    F32 alpha;                      // 0x8C
    union {
        GP(TextureAnim) textureAnim;    // 0x90
        struct {
            S16 texture;            // -1 for none
            S16 frameTime;
        } fileAnim;                 // the same in the file
    };
    GP(InstanceInfo) info;          // 0x94
    U16 unk_98;
    U16 lightMask;                  // 0x9A: kLightMask bits
    S32 id;                         // 0x9C
    GP(LightSet) lights;            // 0xA0
    F32 lightScale;                 // 0xA4
    U16 unk_A8;
    U16 flags2;                     // 0xAA: kInstanceOverOverlay; 0x2 has an unknown meaning
    F32 fadeDistance;               // 0xAC: fades out beyond it, or in when negative

    // The model for a view distance.
    Model* Lod(float distance) const {
        if (!(flags & kInstanceLods)) return model;
        if (!(distance >= lods->distance[0])) return lods->models[0];
        if (!(distance >= lods->distance[1])) return lods->models[1];
        return lods->models[2];
    }
    // The same, 0 for an effect.
    Model* GetModel(float distance) const {
        if (state & kInstanceEffect) return 0;
        if (!(flags & kInstanceLods)) return model;
        if (!(distance >= lods->distance[0])) return lods->models[0];
        if (!(distance >= lods->distance[1])) return lods->models[1];
        return lods->models[2];
    }
    // The box in model space.
    Aabb* GetBox(float distance) const {
        if (state & kInstanceEffect) return effect->GetBox();
        return &Lod(distance)->box;
    }
    Sphere& Bounds() { return *(Sphere*)&center; }
    void UpdateBounds();            // game/lodbounds.h
    void UpdateBounds(float scale); // game/lodbounds.h
};
SIZE_CHECK(Instance, 0xB0);
OFFSET_CHECK(Instance, box, 0x60);
OFFSET_CHECK(Instance, model, 0x78);
OFFSET_CHECK(Instance, alpha, 0x8C);
OFFSET_CHECK(Instance, info, 0x94);
OFFSET_CHECK(Instance, lights, 0xA0);
OFFSET_CHECK(Instance, fadeDistance, 0xAC);

// Layout of a vertex buffer and its data.
struct VertexBuffer {
    U32 mask;                       // 1 colour, 2 normal, 4 second colour
    U32 texCoordType[8];            // 0x04: bits 1, 2, 4, 8 for 1 to 4 floats
    S32 stride;                     // 0x24
    S32 count;                      // 0x28
    GP(char) data;                  // 0x2C
    S32 size;                       // 0x30
    U32 texCoordCount;              // 0x34
    S32 colorOffset;                // 0x38
    S32 color2Offset;               // 0x3C
    S32 normalOffset;               // 0x40
    S32 texCoordOffset[8];          // 0x44
    S32 texCoordSize[8];            // 0x64: floats in each
    S32 frameSize;                  // 0x84
    S32 drawn;                      // 0x88: the GPU may be reading the data
};
SIZE_CHECK(VertexBuffer, 0x8C);
OFFSET_CHECK(VertexBuffer, data, 0x2C);
OFFSET_CHECK(VertexBuffer, texCoordOffset, 0x44);

// Owner of a vertex buffer, with access to the vertices.
struct VertexBufferRef {
    GP(VertexBuffer) buffer;

    Vec3f& Pos(int i) { return *(Vec3f*)(buffer->data + i * buffer->stride); }
    Vec3f& Normal(int i) { return *(Vec3f*)(buffer->data + (i * buffer->stride + buffer->normalOffset)); }
    U32& Color(int i) { return *(U32*)(buffer->data + (i * buffer->stride + buffer->colorOffset)); }
    Vec2f& TexCoord(int i, int set = 0) {
        return *(Vec2f*)(buffer->data + (i * buffer->stride + buffer->texCoordOffset[set]));
    }
    void SetPos(int i, const Vec3f& p) { Pos(i) = p; }
    void SetColor(int i, U32 c) { Color(i) = c; }
    void SetTexCoord(int i, const Vec2f& t) { TexCoord(i) = t; }
};
SIZE_CHECK(VertexBufferRef, 0x4);

// The same with its constructor and destructor, which are calls.
struct WaterVertices : VertexBufferRef {
    WaterVertices();             // 0x802C0BCC
    ~WaterVertices();            // 0x802C0BD8
};
SIZE_CHECK(WaterVertices, 0x04);

// A run of indices that is drawn as one triangle strip.
struct ProcStrip {
    S32 first;
    S32 count;
};
// The same as an element of an array.
struct StripRun : ProcStrip {
    StripRun() {}
    StripRun(const StripRun& o)
    {
        first = o.first;
        count = o.count;
    }
};

// Strips, textures and display list of a ProcModel (graphics/proc_model.cpp).
struct ProcGeometry {
    Array<StripRun> strips;
    Array<U16> indices;             // 0x18
    GP(TevMaterial) materials[8];   // 0x30
    S16 textures[8];                // 0x50
    U8 wrapS[8];                    // 0x60
    U8 wrapT[8];                    // 0x68
    U8 filter[8];                   // 0x70
    U8 blend[8];                    // 0x78
    GP(void) displayList;           // 0x80
    S32 displayListSize;            // 0x84

    ProcGeometry();
    ~ProcGeometry();
    void FreeDisplayList();         // it has to be built again
};
SIZE_CHECK(ProcGeometry, 0x88);
OFFSET_CHECK(ProcGeometry, materials, 0x30);

// A mesh that the game builds and changes itself.
struct ProcModel {
    GP(VertexBufferRef) vertices;
    GP(void) textures;              // 0x04: a TextureSet or TextureSetFile, never read
    S32 unk_08;                     // 0x08
    S32 mode;                       // 0x0C
    S32 layerCount;                 // 0x10: -1 for the number in the vertex buffer
    GP(ProcGeometry) geometry;      // 0x14

    ProcModel();
    virtual ~ProcModel();           // slot 0
    virtual void Draw(Instance* inst, const Mtx44* mtx, const Mtx44* view, float distance); // slot 1, vtable +0x10

    void SetTextures(void* set, int b) {
        textures = set;
        unk_08 = b;
    }
};
SIZE_CHECK(ProcModel, 0x1C);

// Chooses how much work a soft body gets: 0 to 3 by distance, 4 seen and 5 not seen by a view.
// MeshLODBase is descriptive.
struct MeshLODBase {
    virtual int GetLevel(const Vec3f* pos) = 0;     // slot 0
};
struct MeshLOD : MeshLODBase {
    S32 viewCount;                  // 0x04
    GP(GP(Mtx44)) views;            // 0x08
    // Settings; the distances are stored squared, the angle as the square of its cosine.
    F32 dist[3];                    // 0x0C: FocusDist, HighDist, MediumDist
    F32 PeripheryAcceptDist;        // 0x18
    F32 PeripheryRejectDist;        // 0x1C
    F32 PeripheryRejectAngle;       // 0x20

    MeshLOD();
    ~MeshLOD();
    virtual int GetLevel(const Vec3f* pos);         // slot 0
};
SIZE_CHECK(MeshLOD, 0x24);
OFFSET_CHECK(MeshLOD, dist, 0x0C);

// The secondary models (cloth, game/chain.h) of an actor.
struct SecondaryModelSet {
    GP(Instance) owner;
    S32 count;
    S32 capacity;
    GP(Instance) instances;         // 0x0C: each draws a SecondaryModel
    S32 simulated;                  // 0x10: one of them ran the full simulation in the last update
};
SIZE_CHECK(SecondaryModelSet, 0x14);

// Instance that belongs to an attacher.
struct PooledInstance {
    GP(PooledInstance) next;
    GP(struct Attacher) owner;
    Instance inst;                  // 0x08
    InstanceInfo info;              // 0xB8
};
SIZE_CHECK(PooledInstance, 0xF8);
OFFSET_CHECK(PooledInstance, info, 0xB8);

struct InstancePool {
    S32 count;
    GP(PooledInstance) records;
    struct List {
        GP(PooledInstance) head;
        S32 link;                   // offset of the next pointer
        GP(PooledInstance) tail;
    } free, used;                   // 0x08, 0x14
};
SIZE_CHECK(InstancePool, 0x20);

// Attacher::flags
enum {
    kAttacherInstance = 0x1,        // the low four bits say what is attached
    kAttacherEmitter = 0x2,
    kAttacherWind = 0x4,
    kAttacherActor = 0x8,
    kAttacherKindMask = 0xF,
    kAttacherDisabled = 0x10,
    kAttacherDirection = 0x20,      // keeps dir along the z axis of the bone
    kAttacherNotify = 0x40,         // tells the actor that it was moved
    kAttacherEuler = 0x80           // rebuilds the rotation from its angles
};

// Keeps something at a place on a bone of an actor (name from the script functions).
struct Attacher {
    union {
        U32 id;                     // 0 when free
        struct {
            U16 index;              // in AttacherMgr::records
            U16 serial;
        } idParts;
    };
    GP(Attacher) next;
    GP(CActor) owner;               // 0x08
    F32 life;                       // 0x0C: seconds, 0 for ever
    Vec3f pos;                      // 0x10: in the world
    Vec3f local;                    // 0x1C: in the space of the bone
    Vec3f angles;                   // 0x28
    GP(Bone) bone;                  // 0x34
    U16 flags;                      // 0x38
    char unk_3A[2];
    Vec3f dir;                      // 0x3C
    F32 dirLength;                  // 0x48
    union {
        GP(PooledInstance) instance;    // 0x4C
        U32 emitter;                    // id of an Emitter
        GP(CActor) actor;
        U32 wind;
    };
};
SIZE_CHECK(Attacher, 0x50);
OFFSET_CHECK(Attacher, bone, 0x34);
OFFSET_CHECK(Attacher, dir, 0x3C);
OFFSET_CHECK(Attacher, instance, 0x4C);

struct AttacherMgr {
    struct List {
        GP(Attacher) head;
        S32 link;                   // offset of the next pointer
        GP(Attacher) tail;
    } free, used;                   // 0x00, 0x0C
    GP(Attacher) records;           // 0x18
    U16 serial;                     // 0x1C
    char unk_1E[2];
    S32 count;                      // 0x20
    Vec3f rayStart;                 // 0x24: last ray cast at the boxes of an actor
    Vec3f rayDir;                   // 0x30
};
SIZE_CHECK(AttacherMgr, 0x3C);
OFFSET_CHECK(AttacherMgr, records, 0x18);
OFFSET_CHECK(AttacherMgr, rayStart, 0x24);

extern "C" {
extern AttacherMgr gAttacherMgr;            // the attacher manager
extern InstancePool gInstancePool;           // instances for the attachers
extern MeshLOD gMeshLod;                // detail levels of the soft bodies
extern GP(Instance) gDrawnInstance;           // the instance that is being drawn
extern ModelRef gFoundModelRef;               // result of Model__FindLoaded
}

#endif
