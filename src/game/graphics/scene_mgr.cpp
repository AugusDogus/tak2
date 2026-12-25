// The scenes (SceneMgr__*): cameras with a tree of model instances. Setup, the trees, the buckets that instances are
// sorted into for drawing, and the counters of a frame.
#define OWNS_80299188
#include "game/functions.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/model.h"
#include "game/simple.h"

// SceneNode::flags
enum {
    kSceneNode_KindMask = 3,            // 0: an instance, 1: a partition; others are not drawn themselves
    kSceneNode_Done = 0x10000000,       // scenes can share a tree: mark of the loops over all scenes
    kSceneNode_Sky = 0x20000000,        // tested against the frustum of the sky
    kSceneNode_Hidden = 0x40000000,
    kSceneNode_Used = 0x80000000
};
enum { kInstanceSky = 0x200 };          // Instance::flags

// Node in the tree of a scene. An instance has a node in each tree it is in.
struct SceneNode {
    GP(Instance) instance;
    GP(SceneNode) child;                // 0x04
    GP(SceneNode) next;                 // 0x08
    GP(SceneNode) parent;               // 0x0C
    GP(SceneNode) nextInBucket;         // 0x10
    U32 flags;                          // 0x14
};
SIZE_CHECK(SceneNode, 0x18);

// Named region of the level with a tree of its own. The last one of a table can be boundless: it takes what is
// in none of the others.
struct ScenePartition {
    Aabb box;
    char name[0x20];                    // 0x18
    GP(ObbShape) obb;                   // 0x38
    char unk_3C[0x48];
    U32 flags;                          // 0x84
    GP(SceneNode) node;                 // 0x88
    S32 fileNumber;                     // 0x8C, -1: no file
};
OFFSET_CHECK(ScenePartition, obb, 0x38);
OFFSET_CHECK(ScenePartition, flags, 0x84);
enum { kPartitionNoFile = 4 };          // ScenePartition::flags

// The instances of a scene are drawn bucket after bucket. A bucket is an array of lists: slices of the distance.
enum SceneBucket {
    kBucketFirst = 0,                   // seven layers
    kBucketOpaque = 1,
    kBucketSpecial = 2,
    kBucketTransparent = 3,             // drawn from far to near
    kBucketLast = 4,                    // seven layers
    kBucketCount = 5
};
// How many slices each bucket has.
struct BucketSizes { S32 n[kBucketCount]; };

struct SceneMgr {
    GP(Scene) records;
    GfxSList<Scene> free;               // 0x04
    GfxSList<Scene> used;               // 0x10
    U16 serial;                         // 0x1C
    S32 recordCount;                    // 0x20
    GP(SceneNode) nodes;                // 0x24
    S32 nodeCount;                      // 0x28
    S32 drawing;                        // 0x2C, 0: SceneMgr__RenderAll does nothing
    S32 attaching;                      // 0x30, 0: no instances are added
    S32 usePartitions;                  // 0x34
    GP(Scene) iterator;                 // 0x38
    GP(Scene) current;                  // 0x3C, being drawn
    GP(GP(SceneNode)) lists;            // 0x40, the slices of all buckets
    S32 listCount;                      // 0x44
    GP(GP(SceneNode)) buckets[kBucketCount];    // 0x48, parts of lists
    BucketSizes sizes;                  // 0x5C
    GP(GP(SceneNode)) reservedLists;    // 0x70, used when lists is given up
    BucketSizes reservedSizes;          // 0x74
    S32 useReserved;                    // 0x88, new scenes take reservedSizes
    S32 frame;                          // 0x8C, InstanceInfo::drawnFrame is compared with it
    S32 partitionMode;                  // 0x90
    char unk_94[0x18];
};
SIZE_CHECK(SceneMgr, 0xAC);
OFFSET_CHECK(SceneMgr, iterator, 0x38);
OFFSET_CHECK(SceneMgr, reservedLists, 0x70);

// SceneStats with the members that the header does not name.
struct SceneCounters {
    S32 drawn, culled;
    S32 unk_08, unk_0C;
    S32 triangles;                      // 0x10
    S32 clippedTriangles, unclippedTriangles;
    S32 vertices;                       // 0x1C, the debug overlay calls them strips
    S32 polygons;                       // 0x20
    S32 culledSpheres, culledBoxes;     // 0x24
    S32 unk_2C[7];                      // not added up
    S32 shadowTriangles, frustumTriangles;      // 0x48
    S32 bonesComputed, bonesUpdated, bonesRendered;     // 0x50
};
SIZE_CHECK(SceneCounters, 0x5C);

struct FrameCounters {
    S32 frame;
    GP(Scene) scenes[10];               // 0x04, drawn in this frame
    SceneCounters total;                // 0x2C
    S32 sceneCount;                     // 0x88
};
OFFSET_CHECK(FrameCounters, sceneCount, 0x88);

extern "C" {
extern SceneMgr lbl_803D6A08;
extern FrameCounters lbl_803D6B0C;
extern S32 lbl_803D6C44[];              // the screen has been cleared already

void AddSceneNode(SceneNode* parent, SceneNode* node) asm("SceneNode__AddChild");
SceneNode* FindSceneNode(SceneNode* root, Instance* instance) asm("SceneNode__FindChild");
void CopyTextureTarget() asm("TexBind__CopyFramebuffer");
void SetRenderTarget(U16 texture, int) asm("TexBind__BeginRenderTarget");
void DrawBucket(Scene* scene, int bucket, Frustum* frustum, Instance* skip) asm("Scene__RenderBucketCulled");

void SceneMgr__LayoutBuckets();
void SceneMgr__InitSceneBuckets(U32 handle);
void SceneMgr__GrowBuckets(S32* sizes);
Scene* SceneMgr__GetScene(U32 handle);
Scene* SceneMgr__FindSceneByType(int type);
Frustum* SceneMgr__NextFrustum();
Scene* SceneMgr__AllocScene();
SceneNode* SceneMgr__AllocSceneNode();
}

static inline SceneCounters* Counters(Scene* scene) { return (SceneCounters*)&scene->stats; }
static inline ScenePartition* GetPartition(const Scene* scene, int i) { return (ScenePartition*)dblGetItem(scene->partitions, i); }
static inline SceneNode* Root(const Scene* scene) { return (SceneNode*)scene->root; }

// A static object of 0x148 bytes that only its constructor and destructor use.
struct UnusedStatic {
    struct Buffer {
        GP(char) data;
        ~Buffer() { if (data) delete data; }
    };
    S32 unk_00, unk_04, unk_08, unk_0C;
    S32 flags;                          // 0x10
    S32 unk_14[2];
    S32 unk_1C, unk_20;
    S32 unk_24;
    S32 unk_28, unk_2C;
    S32 unk_30, unk_34;
    GP(char) data;                      // 0x38
    S32 unk_3C, unk_40, unk_44, unk_48, unk_4C, unk_50, unk_54, unk_58;
    S32 unk_5C[5];
    S32 unk_70[18];
    S32 unk_B8, unk_BC;
    GP(Buffer) buffer;                  // 0xC0
};
OFFSET_CHECK(UnusedStatic, buffer, 0xC0);

extern "C" {

void fn_8029A2C0(UnusedStatic* self) {
    self->flags = 0x20000;
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
    self->unk_28 = 0;
    self->unk_2C = 0;
    self->unk_34 = 0;
    self->data = 0;
    self->unk_3C = 0;
    self->unk_40 = 0;
    self->unk_44 = 0;
    self->unk_48 = 0;
    self->unk_4C = 0;
    self->unk_50 = 0;
    self->unk_54 = 0;
    self->unk_58 = 0;
    self->unk_B8 = 0;
    self->unk_BC = 0;
    self->buffer = 0;
    for (int i = 4; i >= 0; i--) self->unk_5C[i] = 0;
}

void fn_8029A340(UnusedStatic* self, int flags) {
    if (self->data) delete[] self->data;
    delete self->buffer;
    self->data = 0;
    self->buffer = 0;
    self->unk_3C = 0;
    self->unk_44 = 0;
    self->unk_40 = 0;
    self->unk_4C = 0;
    self->unk_48 = 0;
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_1C = 0;
    self->unk_28 = 0;
    self->unk_54 = 0;
    self->unk_BC = 0;
    for (int i = 4; i >= 0; i--) self->unk_5C[i] = 0;
    if (flags & 1) delete self;
}

// Sets up the manager with room for a number of scenes and of instances in them.
void SceneMgr__Initialize(int sceneCount, int nodeCount) {
    memset(&lbl_803D6A08, 0, sizeof(SceneMgr));
    lbl_803D6A08.recordCount = sceneCount;
    lbl_803D6A08.records = (Scene*)MemAlloc(sceneCount * sizeof(Scene), 8);
    SList__Init(&lbl_803D6A08.free, 0);
    SList__LinkArray(&lbl_803D6A08.free, lbl_803D6A08.records, lbl_803D6A08.recordCount, sizeof(Scene));
    SList__Init(&lbl_803D6A08.used, 0);
    for (Scene* scene = lbl_803D6A08.free.head; scene; scene = scene->next) scene->handle = 0;
    SceneMgr* mgr = &lbl_803D6A08;
    mgr->nodeCount = nodeCount;
    mgr->nodes = (SceneNode*)MemAlloc(nodeCount * sizeof(SceneNode), 8);
    for (int i = 0; i < lbl_803D6A08.nodeCount; i++) SceneNode__Init(&lbl_803D6A08.nodes[i]);
    lbl_803D6A08.drawing = 1;
    lbl_803D6A08.attaching = 1;
}

// Removes all scenes and nodes, and the bucket lists except the reserved ones.
void SceneMgr__Reset() {
    Scene* scene;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) Scene__FreeOverlay(scene);
    SList__Init(&lbl_803D6A08.free, 0);
    SceneMgr* mgr = &lbl_803D6A08;
    SList__LinkArray(&lbl_803D6A08.free, mgr->records, mgr->recordCount, sizeof(Scene));
    SList__Init(&mgr->used, 0);
    for (scene = mgr->free.head; scene; scene = scene->next) scene->handle = 0;
    for (int i = 0; i < lbl_803D6A08.nodeCount; i++) SceneNode__Init(&lbl_803D6A08.nodes[i]);
    SceneMgr* m = &lbl_803D6A08;
    if (m->lists && m->lists != m->reservedLists) {
        MemFree(m->lists);
        if (m->reservedLists) {
            m->lists = m->reservedLists;
            m->sizes = m->reservedSizes;
            SceneMgr__LayoutBuckets();
        } else {
            m->lists = 0;
            m->listCount = 0;
            memset(m->buckets, 0, sizeof(m->buckets));
            memset(&m->sizes, 0, sizeof(m->sizes));
        }
    }
    SceneMgr* last = &lbl_803D6A08;
    last->drawing = 1;
    last->attaching = 1;
    last->useReserved = 0;
}

// Shuts the manager down and frees its memory.
void SceneMgr__Shutdown() {
    for (Scene* scene = lbl_803D6A08.used.head; scene; scene = scene->next) Scene__FreeOverlay(scene);
    SceneMgr* mgr = &lbl_803D6A08;
    if (mgr->records) MemFree(mgr->records);
    if (mgr->nodes) MemFree(mgr->nodes);
    if (mgr->lists && mgr->lists != mgr->reservedLists) MemFree(mgr->lists);
    mgr = &lbl_803D6A08;
    if (mgr->reservedLists) MemFree(mgr->reservedLists);
    memset(mgr, 0, sizeof(SceneMgr));
}

// Divides `lists` among the buckets.
void SceneMgr__LayoutBuckets() {
    lbl_803D6A08.listCount = 0;
    for (int i = 0; i < kBucketCount; i++) {
        lbl_803D6A08.buckets[i] = lbl_803D6A08.lists + lbl_803D6A08.listCount;
        lbl_803D6A08.listCount += lbl_803D6A08.sizes.n[i];
    }
}

// Creates a scene and returns its handle, 0 if there are too many. A kSceneTexture is drawn into a texture.
U32 SceneMgr__CreateScene(Mtx44* camera, int type, int texture) {
    Scene* scene = SceneMgr__AllocScene();
    if (!scene) return 0;
    SList__PushFront(&lbl_803D6A08.used, scene);
    scene->type = type;
    scene->texture = texture;
    scene->camera = camera;
    View__Init(&scene->view);
    scene->root = 0;
    scene->cullPartitions = 0;
    scene->enabled = 0;
    scene->locked = 0;
    SceneMgr__InitSceneBuckets(scene->handle);
    return scene->handle;
}

void SceneMgr__DestroyScene(U32 handle) {
    Scene* scene = SceneMgr__GetScene(handle);
    if (scene) {
        Scene__FreeOverlay(scene);
        scene->handle = 0;
        SList__Remove(&lbl_803D6A08.used, scene);
        SList__PushFront(&lbl_803D6A08.free, scene);
    }
}

// Slices of `size` up to the far plane.
static inline int SliceCount(const View& view, float size) {
    if (size <= 0.0f) return 0;
    return (int)(view.farClip * size);
}

// Sets the slices of the buckets for a scene, and makes room for them. Transparent instances are sorted by distance.
void SceneMgr__InitSceneBuckets(U32 handle) {
    Scene* scene = SceneMgr__GetScene(handle);
    if (!scene) return;
    for (int i = 0; i < kBucketCount; i++) {
        scene->lodMode[i] = 0;
        scene->lodScale[i] = 1.0f;
        switch (i) {
        case kBucketFirst: scene->lodCount[i] = 7; break;
        case kBucketLast: scene->lodMode[i] = 1; scene->lodCount[i] = 7; break;
        case kBucketOpaque: scene->lodCount[i] = 1; break;
        case kBucketSpecial: scene->lodCount[i] = 1; break;
        case kBucketTransparent: scene->lodCount[i] = SliceCount(scene->view, 1.1f); break;
        default: scene->lodCount[i] = 1; break;
        }
        if (lbl_803D6A08.useReserved) scene->lodCount[i] = lbl_803D6A08.reservedSizes.n[i];
    }
    SceneMgr__GrowBuckets(scene->lodCount);
}

// Makes the buckets at least as large as `sizes`.
void SceneMgr__GrowBuckets(S32* sizes) {
    int total = 0;
    int grown = 0;
    SceneMgr* mgr = &lbl_803D6A08;
    for (int i = 0; i < kBucketCount; i++) {
        if (sizes[i] > mgr->sizes.n[i]) {
            mgr->sizes.n[i] = sizes[i];
            grown = 1;
        }
        total += mgr->sizes.n[i];
    }
    if (grown) {
        mgr = &lbl_803D6A08;
        if (mgr->lists && mgr->lists != mgr->reservedLists) MemFree(mgr->lists);
        int bytes = total * sizeof(SceneNode*);
        lbl_803D6A08.lists = (GP(SceneNode)*)MemAlloc(bytes, 8);
        memset(lbl_803D6A08.lists, 0, bytes);
        SceneMgr__LayoutBuckets();
    }
}

// Draws all scenes, those of type kSceneTexture first. Without a scene the screen is only cleared.
void SceneMgr__RenderAll() {
    SceneMgr* mgr = &lbl_803D6A08;
    if (!mgr->drawing) return;
    mgr->frame++;
    if (!mgr->used.head && !lbl_803D6C44[0]) {
        Gfx__Clear(gScreenWidth.flags, (char*)&gScreenWidth.unk_34, 0);
        return;
    }
    ParticleMgr__ResetRenderState();
    Scene* scene;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->type == kSceneTexture) {
            SetRenderTarget(scene->texture, 0);
            Scene__Render(scene, 0);
            CopyTextureTarget();
        }
    }
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (scene->type == kSceneScreen) Scene__Render(scene, 0);
    lbl_803D6A08.current = 0;
}

// Draws the instances of all buckets again, only those in the frustum (0: all) and not `skip`.
void SceneMgr__RenderAllBucketsCulled(Scene* scene, Frustum* frustum, Instance* skip) {
    for (int i = 0; i < kBucketCount; i++) DrawBucket(scene, i, frustum, skip);
}

// The scene of a handle, 0 if it does not exist any more.
Scene* SceneMgr__GetScene(U32 handle) {
    Scene* scene = &lbl_803D6A08.records[handle >> 16];
    if (scene->handle != handle) return 0;
    return scene;
}

// First scene of a SceneType.
Scene* SceneMgr__FindSceneByType(int type) {
    if (type == kSceneAny) return lbl_803D6A08.used.head;
    Scene* scene = lbl_803D6A08.used.head;
    while (scene && scene->type != type) scene = scene->next;
    return scene;
}

// Next scene of a SceneType after `scene`.
Scene* SceneMgr__FindSceneInListByType(Scene* scene, int type) {
    if (type == kSceneAny) return scene->next;
    scene = scene->next;
    while (scene && scene->type != type) scene = scene->next;
    return scene;
}

// View of the scene that is being drawn.
View* SceneMgr__GetCurrentView() {
    if (!lbl_803D6A08.current) return 0;
    return &lbl_803D6A08.current->view;
}

// Sets the tree and the partitions of a scene, of all scenes for handle 0.
int SceneMgr__SetSceneTree(SceneNode* root, DatabaseTable* partitions, U32 handle) {
    if (handle) {
        Scene* scene = SceneMgr__GetScene(handle);
        if (!scene) return 0;
        if (scene->locked) return 1;
        scene->root = root;
        scene->partitions = partitions;
        if (partitions) {
            scene->partitionCount = partitions->count;
            if (((ScenePartition*)dblGetItem(partitions, partitions->count - 1))->box.hi.x == 3.39e38f)
                scene->partitionCount = partitions->count - 1;
        }
        scene->cullPartitions = 0;
        if (partitions) {
            for (int i = 0; i < ((DatabaseTable*)scene->partitions)->count; i++) {
                if (GetPartition(scene, i)->fileNumber != -1) {
                    scene->cullPartitions = 1;
                    break;
                }
            }
        }
        return 1;
    }
    int result = 1;
    for (Scene* scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (!SceneMgr__SetSceneTree(root, partitions, scene->handle)) result = 0;
    return result;
}

// Node of the instance in the tree of the scene or in one of its partitions.
SceneNode* SceneMgr__IsInstanceInScene(Instance* instance, U32 handle) {
    Scene* scene = SceneMgr__GetScene(handle);
    if (!scene) return 0;
    if (!scene->root) return 0;
    SceneNode* node = FindSceneNode(Root(scene), instance);
    if (node) return node;
    if (scene->partitions) {
        for (int i = 0; i < ((DatabaseTable*)scene->partitions)->count; i++) {
            node = FindSceneNode(GetPartition(scene, i)->node, instance);
            if (node) return node;
        }
    }
    return 0;
}

static inline float Volume(const Vec3f& size) { return size.x * size.y * size.z; }

// Adds an instance to a scene, or with handle 0 to all. With partitions it goes into the one called `name`; without a
// name into the one that shares the most volume with its box, the smaller one of two equals.
int SceneMgr__AttachInstance(Instance* instance, U32 handle, const char* name) {
    if (!lbl_803D6A08.attaching) return 0;
    if (handle) {
        Scene* scene = SceneMgr__GetScene(handle);
        if (!scene) return 0;
        if (scene->locked) return 1;
        if (!scene->root) return 0;
        if (SceneMgr__IsInstanceInScene(instance, handle)) return 1;
        int index = -1;
        SceneNode* parent = Root(scene);
        if (scene->partitions && lbl_803D6A08.usePartitions) {
            SceneNode* best = 0;
            if (name) {
                for (int i = 0; i < scene->partitionCount; i++) {
                    ScenePartition* partition = GetPartition(scene, i);
                    if (!strcasecmp(name, partition->name)) {
                        best = partition->node;
                        index = i;
                        break;
                    }
                }
            } else {
                float most = 0.1f;
                float least = 3.39e38f;
                for (int i = 0; i < scene->partitionCount; i++) {
                    ScenePartition* partition = GetPartition(scene, i);
                    Aabb common;
                    if (AABB__Intersect(&partition->box, &instance->box, &common)) {
                        Vec3f d = common.hi - common.lo;
                        float shared = d.x * d.y * d.z;
                        if (!(shared < most)) {
                            d = partition->box.hi - partition->box.lo;
                            float size = d.x * d.y * d.z;
                            int better = 0;
                            if (shared > most || (shared == most && !(size >= least))) better = 1;
                            if (better) {
                                best = partition->node;
                                most = shared;
                                least = size;
                                index = i;
                            }
                        }
                    }
                }
            }
            if (best) parent = best;
        }
        SceneNode* node = SceneMgr__AllocSceneNode();
        if (!node) return 0;
        node->flags &= ~kSceneNode_KindMask;
        node->instance = instance;
        AddSceneNode(parent, node);
        CActor* actor = instance->info->actor;
        if (actor && IsType(actor, kClass_Simple)) ((CSimple*)actor)->visibilitySet = index;
        if (instance->flags & kInstanceSky)
            for (SceneNode* n = node; n; n = n->parent) n->flags |= kSceneNode_Sky;
        return 1;
    } else {
        Scene* scene;
        for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
            if (scene->root) Root(scene)->flags &= ~kSceneNode_Done;
        int result = 1;
        for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
            if (scene->root && !(Root(scene)->flags & kSceneNode_Done)) {
                if (!SceneMgr__AttachInstance(instance, scene->handle, name)) result = 0;
                Root(scene)->flags |= kSceneNode_Done;
            }
        }
        return result;
    }
}

// The same with the index of the partition, -1 for none.
int SceneMgr__AttachInstanceToPartition(Instance* instance, int partition, U32 handle) {
    if (!lbl_803D6A08.attaching) return 0;
    Scene* scene;
    if (handle) {
        Scene* scene = SceneMgr__GetScene(handle);
        if (!scene) return 0;
        if (!scene->locked) {
            if (!scene->root) return 0;
            if (!SceneMgr__IsInstanceInScene(instance, handle)) {
                SceneNode* parent = Root(scene);
                if (partition != -1) parent = GetPartition(scene, partition)->node;
                SceneNode* node = SceneMgr__AllocSceneNode();
                node->instance = instance;
                node->flags &= ~kSceneNode_KindMask;
                AddSceneNode(parent, node);
                CActor* actor = instance->info->actor;
                if (actor && IsType(actor, kClass_Simple)) ((CSimple*)actor)->visibilitySet = partition;
            }
        }
        return 1;
    }
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (scene->root) Root(scene)->flags &= ~kSceneNode_Done;
    int result = 1;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->root && !(Root(scene)->flags & kSceneNode_Done)) {
            if (!SceneMgr__AttachInstanceToPartition(instance, partition, scene->handle)) result = 0;
            Root(scene)->flags |= kSceneNode_Done;
        }
    }
    return result;
}

// Takes an instance out of a scene, or with handle 0 out of all.
void SceneMgr__DetachInstance(Instance* instance, U32 handle) {
    if (handle) {
        Scene* scene = SceneMgr__GetScene(handle);
        if (!scene) return;
        if (scene->locked) return;
        if (!scene->root) return;
        SceneNode* node = SceneMgr__IsInstanceInScene(instance, handle);
        if (node) {
            SceneNode__Unlink(node);
            node->flags &= ~kSceneNode_Used;
        }
        return;
    }
    Scene* scene;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (scene->root) Root(scene)->flags &= ~kSceneNode_Done;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->root && !(Root(scene)->flags & kSceneNode_Done)) {
            SceneMgr__DetachInstance(instance, scene->handle);
            Root(scene)->flags |= kSceneNode_Done;
        }
    }
}

// Is the instance in the scene, or with handle 0 in any?
int SceneMgr__FindSceneOfInstance(Instance* instance, U32 handle) {
    if (handle) {
        Scene* scene = SceneMgr__GetScene(handle);
        if (!scene) return 0;
        if (!scene->root) return 0;
        return SceneMgr__IsInstanceInScene(instance, handle) != 0;
    }
    for (Scene* scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (SceneMgr__FindSceneOfInstance(instance, scene->handle) == 1) return 1;
    return 0;
}

// Chooses the partition of an instance again after it has moved.
void SceneMgr__ReattachInstance(Instance* instance, U32 handle) {
    if (handle) {
        Scene* scene = SceneMgr__GetScene(handle);
        if (!scene) return;
        if (!scene->partitions) return;
        if (!SceneMgr__FindSceneOfInstance(instance, handle)) return;
        SceneMgr__DetachInstance(instance, handle);
        SceneMgr__AttachInstance(instance, handle, 0);
        return;
    }
    Scene* scene;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (scene->root) Root(scene)->flags &= ~kSceneNode_Done;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->root && !(Root(scene)->flags & kSceneNode_Done)) {
            SceneMgr__ReattachInstance(instance, scene->handle);
            Root(scene)->flags |= kSceneNode_Done;
        }
    }
}

// Goes through the scenes for their frustums: this gives the first one, SceneMgr__NextFrustum the next, 0 at the end.
Frustum* SceneMgr__FirstFrustum() {
    SceneMgr* mgr = &lbl_803D6A08;
    mgr->iterator = mgr->used.head;
    return SceneMgr__NextFrustum();
}

Frustum* SceneMgr__NextFrustum() {
    SceneMgr* mgr = &lbl_803D6A08;
    Scene* scene = mgr->iterator;
    Frustum* frustum;
    if (!scene) frustum = 0;
    else {
        mgr->iterator = scene->next;
        frustum = &scene->view.frustum;
    }
    return frustum;
}

// Allocates the reserved bucket lists, which are kept when the scenes are removed.
void SceneMgr__ReserveBuckets(int first, int opaque, int transparent, int last, int special) {
    SceneMgr* mgr = &lbl_803D6A08;
    if (mgr->lists && mgr->lists == mgr->reservedLists) {
        mgr->lists = 0;
        memset(&mgr->sizes, 0, sizeof(mgr->sizes));
    }
    SceneMgr* m = &lbl_803D6A08;
    if (m->reservedLists) MemFree(m->reservedLists);
    m->reservedLists = 0;
    m->reservedSizes.n[kBucketFirst] = first;
    m->reservedSizes.n[kBucketOpaque] = opaque;
    m->reservedSizes.n[kBucketSpecial] = special;
    m->reservedSizes.n[kBucketTransparent] = transparent;
    m->reservedSizes.n[kBucketLast] = last;
    int count = first + opaque + transparent + last + special;
    if (count) {
        m->reservedLists = (GP(SceneNode)*)MemAlloc(count * sizeof(SceneNode*), 8);
        if (!m->lists) {
            m->lists = m->reservedLists;
            m->sizes = m->reservedSizes;
            SceneMgr__LayoutBuckets();
        }
    }
}

// Lets new scenes take the sizes of the reserved bucket lists.
void SceneMgr__UseReservedBuckets(int on) { lbl_803D6A08.useReserved = on; }

// Is the point outside of all partitions that have a file of their own? The last partition is not looked at.
// Always 1 for a level without such partitions.
int SceneMgr__IsOutsidePartitions(Vec3f* point) {
    Scene* scene = SceneMgr__FindSceneByType(kSceneScreen);
    if (!Scene__CullsPartitions(scene)) return 1;
    for (int i = 0; i < ((DatabaseTable*)scene->partitions)->count - 1; i++) {
        ScenePartition* partition = GetPartition(scene, i);
        if (partition->flags & kPartitionNoFile) continue;
        if (partition->obb->Contains(*point)) return 0;
    }
    return 1;
}

// The start of a Scene with the two halves of its handle.
struct SceneHead {
    GP(Scene) next;
    S16 index;
    U16 serial;
};

// Takes a scene from the free list and gives it a new handle, never 0.
Scene* SceneMgr__AllocScene() {
    Scene* scene = (Scene*)SList__PopFront(&lbl_803D6A08.free);
    Scene* result = 0;
    if (scene) {
        memset(scene, 0, sizeof(Scene));
        SceneMgr* mgr = &lbl_803D6A08;
        SceneHead* head = (SceneHead*)scene;
        head->index = scene - mgr->records;
        head->serial = mgr->serial++;
        if (scene->handle == 0) head->serial = mgr->serial++;
        result = scene;
    }
    return result;
}

SceneNode* SceneMgr__AllocSceneNode() {
    for (int i = 0; i < lbl_803D6A08.nodeCount; i++) {
        if (lbl_803D6A08.nodes[i].flags & kSceneNode_Used) continue;
        SceneNode__Init(&lbl_803D6A08.nodes[i]);
        lbl_803D6A08.nodes[i].flags |= kSceneNode_Used;
        return &lbl_803D6A08.nodes[i];
    }
    return 0;
}

// Forgets which scenes were drawn, at the beginning of a frame.
void RenderStats__BeginFrame() { lbl_803D6B0C.sceneCount = 0; }

// Counts the frame and adds up the counters of its scenes.
void RenderStats__EndFrame() {
    FrameCounters* frame = &lbl_803D6B0C;
    lbl_803D6B0C.frame++;
    if (frame->sceneCount == 1) {
        frame->total = *Counters(frame->scenes[0]);
        return;
    }
    memset(&frame->total, 0, sizeof(SceneCounters));
    if (frame->sceneCount > 1) {
        for (int i = 0; i < frame->sceneCount; i++) {
            SceneCounters* counters = Counters(lbl_803D6B0C.scenes[i]);
            lbl_803D6B0C.total.drawn += counters->drawn;
            lbl_803D6B0C.total.culled += counters->culled;
            lbl_803D6B0C.total.unk_0C += counters->unk_0C;
            lbl_803D6B0C.total.triangles += counters->triangles;
            lbl_803D6B0C.total.clippedTriangles += counters->clippedTriangles;
            lbl_803D6B0C.total.unclippedTriangles += counters->unclippedTriangles;
            lbl_803D6B0C.total.unk_08 += counters->unk_08;
            lbl_803D6B0C.total.vertices += counters->vertices;
            lbl_803D6B0C.total.polygons += counters->polygons;
            lbl_803D6B0C.total.culledSpheres += counters->culledSpheres;
            lbl_803D6B0C.total.culledBoxes += counters->culledBoxes;
            lbl_803D6B0C.total.shadowTriangles += counters->shadowTriangles;
            lbl_803D6B0C.total.frustumTriangles += counters->frustumTriangles;
            lbl_803D6B0C.total.bonesComputed += counters->bonesComputed;
            lbl_803D6B0C.total.bonesUpdated += counters->bonesUpdated;
            lbl_803D6B0C.total.bonesRendered += counters->bonesRendered;
        }
    }
}

// Notes that a scene is drawn in this frame and clears its counters.
void RenderStats__AddScene(Scene* scene) {
    FrameCounters* frame = &lbl_803D6B0C;
    frame->scenes[frame->sceneCount++] = scene;
    memset(&scene->stats, 0, sizeof(SceneStats));
}

// How Scene__UpdatePartitionVolumes chooses the partitions to draw: 0 those around the camera, 1 all of them blinking, 2 all, above 2 as 0
// but with outlines.
void SceneMgr__SetPartitionMode(int mode) { lbl_803D6A08.partitionMode = mode; }

}
