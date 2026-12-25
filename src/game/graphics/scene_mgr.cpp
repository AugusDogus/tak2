// The scenes (SceneMgr__*): cameras with a tree of model instances. Setup, the trees, the buckets that instances are
// sorted into for drawing, and the counters of a frame.
#include "game/functions.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/model.h"
#include "game/scene.h"
#include "game/simple.h"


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
enum { kPartitionLoaded = 4 };          // ScenePartition::flags: the tree is there, always set without a file

static inline ScenePartition* GetPartition(const Scene* scene, int i) { return (ScenePartition*)dblGetItem((DatabaseTable*)scene->partitions, i); }

// Static object of 0x148 bytes (lbl_803D68C0) that nothing but its constructor and destructor uses.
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
    lbl_803D6A08.count = sceneCount;
    lbl_803D6A08.records = (Scene*)MemAlloc(sceneCount * sizeof(Scene), 8);
    SList__Init(&lbl_803D6A08.free, 0);
    SList__LinkArray(&lbl_803D6A08.free, lbl_803D6A08.records, lbl_803D6A08.count, sizeof(Scene));
    SList__Init(&lbl_803D6A08.used, 0);
    for (Scene* scene = lbl_803D6A08.free.head; scene; scene = scene->next) scene->handle = 0;
    SceneMgr* mgr = &lbl_803D6A08;
    mgr->nodeCount = nodeCount;
    mgr->nodes = (SceneNode*)MemAlloc(nodeCount * sizeof(SceneNode), 8);
    for (int i = 0; i < lbl_803D6A08.nodeCount; i++) SceneNode__Init(&lbl_803D6A08.nodes[i]);
    lbl_803D6A08.drawing = 1;
    lbl_803D6A08.attaching = 1;
}

// Removes all scenes and nodes, and the slices except the reserved ones.
void SceneMgr__Reset() {
    Scene* scene;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) Scene__FreeOverlay(scene);
    SList__Init(&lbl_803D6A08.free, 0);
    SceneMgr* mgr = &lbl_803D6A08;
    SList__LinkArray(&lbl_803D6A08.free, mgr->records, mgr->count, sizeof(Scene));
    SList__Init(&mgr->used, 0);
    for (scene = mgr->free.head; scene; scene = scene->next) scene->handle = 0;
    for (int i = 0; i < lbl_803D6A08.nodeCount; i++) SceneNode__Init(&lbl_803D6A08.nodes[i]);
    SceneMgr* m = &lbl_803D6A08;
    if (m->slices && m->slices != m->reservedSlices) {
        MemFree(m->slices);
        if (m->reservedSlices) {
            m->slices = m->reservedSlices;
            m->sizes = m->reservedSizes;
            SceneMgr__LayoutBuckets();
        } else {
            m->slices = 0;
            m->sliceCount = 0;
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
    if (mgr->slices && mgr->slices != mgr->reservedSlices) MemFree(mgr->slices);
    mgr = &lbl_803D6A08;
    if (mgr->reservedSlices) MemFree(mgr->reservedSlices);
    memset(mgr, 0, sizeof(SceneMgr));
}

// Divides `slices` among the buckets.
void SceneMgr__LayoutBuckets() {
    lbl_803D6A08.sliceCount = 0;
    for (int i = 0; i < kBucket_Count; i++) {
        lbl_803D6A08.buckets[i] = lbl_803D6A08.slices + lbl_803D6A08.sliceCount;
        lbl_803D6A08.sliceCount += lbl_803D6A08.sizes.n[i];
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

// Slices that reach to the far plane, `perUnit` for each unit of distance.
static inline int SliceCount(const View& view, float perUnit) {
    if (perUnit <= 0.0f) return 0;
    return (int)(view.farClip * perUnit);
}

// Sets the slices of the buckets for a scene, and makes room for them. Transparent instances are sorted by distance.
void SceneMgr__InitSceneBuckets(U32 handle) {
    Scene* scene = SceneMgr__GetScene(handle);
    if (!scene) return;
    for (int i = 0; i < kBucket_Count; i++) {
        scene->sliceOrder[i] = 0;
        scene->sliceDepth[i] = 1.0f;
        switch (i) {
        case kBucket_Presorted: scene->sliceCount[i] = 7; break;
        case kBucket_PresortedLate: scene->sliceOrder[i] = 1; scene->sliceCount[i] = 7; break;
        case kBucket_Normal: scene->sliceCount[i] = 1; break;
        case kBucket_OverOverlay: scene->sliceCount[i] = 1; break;
        case kBucket_Transparent: scene->sliceCount[i] = SliceCount(scene->view, 1.1f); break;
        default: scene->sliceCount[i] = 1; break;
        }
        if (lbl_803D6A08.useReserved) scene->sliceCount[i] = lbl_803D6A08.reservedSizes.n[i];
    }
    SceneMgr__GrowBuckets(scene->sliceCount);
}

// Makes the buckets at least as large as `sizes`.
void SceneMgr__GrowBuckets(S32* sizes) {
    int total = 0;
    int grown = 0;
    SceneMgr* mgr = &lbl_803D6A08;
    for (int i = 0; i < kBucket_Count; i++) {
        if (sizes[i] > mgr->sizes.n[i]) {
            mgr->sizes.n[i] = sizes[i];
            grown = 1;
        }
        total += mgr->sizes.n[i];
    }
    if (grown) {
        mgr = &lbl_803D6A08;
        if (mgr->slices && mgr->slices != mgr->reservedSlices) MemFree(mgr->slices);
        int bytes = total * sizeof(SceneNode*);
        lbl_803D6A08.slices = (GP(SceneNode)*)MemAlloc(bytes, 8);
        memset(lbl_803D6A08.slices, 0, bytes);
        SceneMgr__LayoutBuckets();
    }
}

// Draws all scenes, those of type kSceneTexture first. Without a scene the screen is only cleared.
void SceneMgr__RenderAll() {
    SceneMgr* mgr = &lbl_803D6A08;
    if (!mgr->drawing) return;
    mgr->frame++;
    if (!mgr->used.head && !lbl_803D6BE0.clearScreen) {
        Gfx__Clear(gScreenWidth.clearFlags, &gScreenWidth.clearColor, 0);
        return;
    }
    ParticleMgr__ResetRenderState();
    Scene* scene;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->type == kSceneTexture) {
            TexBind__BeginRenderTarget(scene->texture, 0);
            Scene__Render(scene, 0);
            TexBind__CopyFramebuffer();
        }
    }
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (scene->type == kSceneScreen) Scene__Render(scene, 0);
    lbl_803D6A08.current = 0;
}

// Draws the instances of all buckets once more, with a projected texture: only those in the frustum (0: all) and not `skip`.
void SceneMgr__RenderAllBucketsCulled(Scene* scene, Frustum* frustum, Instance* skip) {
    for (int i = 0; i < kBucket_Count; i++) Scene__RenderBucketCulled(scene, i, frustum, skip);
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
            for (int i = 0; i < scene->partitions->count; i++) {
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
    SceneNode* node = SceneNode__FindChild(scene->root, instance);
    if (node) return node;
    if (scene->partitions) {
        for (int i = 0; i < scene->partitions->count; i++) {
            node = SceneNode__FindChild(GetPartition(scene, i)->node, instance);
            if (node) return node;
        }
    }
    return 0;
}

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
        SceneNode* parent = scene->root;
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
        SceneNode__AddChild(parent, node);
        CActor* actor = instance->info->actor;
        if (actor && IsType(actor, kClass_Simple)) ((CSimple*)actor)->visibilitySet = index;
        if (instance->flags & kInstanceSky)
            for (SceneNode* n = node; n; n = n->parent) n->flags |= kSceneNode_Sky;
        return 1;
    } else {
        Scene* scene;
        for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
            if (scene->root) scene->root->flags &= ~kSceneNode_Done;
        int result = 1;
        for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
            if (scene->root && !(scene->root->flags & kSceneNode_Done)) {
                if (!SceneMgr__AttachInstance(instance, scene->handle, name)) result = 0;
                scene->root->flags |= kSceneNode_Done;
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
                SceneNode* parent = scene->root;
                if (partition != -1) parent = GetPartition(scene, partition)->node;
                SceneNode* node = SceneMgr__AllocSceneNode();
                node->instance = instance;
                node->flags &= ~kSceneNode_KindMask;
                SceneNode__AddChild(parent, node);
                CActor* actor = instance->info->actor;
                if (actor && IsType(actor, kClass_Simple)) ((CSimple*)actor)->visibilitySet = partition;
            }
        }
        return 1;
    }
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next)
        if (scene->root) scene->root->flags &= ~kSceneNode_Done;
    int result = 1;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->root && !(scene->root->flags & kSceneNode_Done)) {
            if (!SceneMgr__AttachInstanceToPartition(instance, partition, scene->handle)) result = 0;
            scene->root->flags |= kSceneNode_Done;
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
        if (scene->root) scene->root->flags &= ~kSceneNode_Done;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->root && !(scene->root->flags & kSceneNode_Done)) {
            SceneMgr__DetachInstance(instance, scene->handle);
            scene->root->flags |= kSceneNode_Done;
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
        if (scene->root) scene->root->flags &= ~kSceneNode_Done;
    for (scene = lbl_803D6A08.used.head; scene; scene = scene->next) {
        if (scene->root && !(scene->root->flags & kSceneNode_Done)) {
            SceneMgr__ReattachInstance(instance, scene->handle);
            scene->root->flags |= kSceneNode_Done;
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

// Allocates the reserved slices, which are kept when the scenes are removed. The arguments are the slices of each bucket.
void SceneMgr__ReserveBuckets(int presorted, int normal, int transparent, int presortedLate, int overOverlay) {
    SceneMgr* mgr = &lbl_803D6A08;
    if (mgr->slices && mgr->slices == mgr->reservedSlices) {
        mgr->slices = 0;
        memset(&mgr->sizes, 0, sizeof(mgr->sizes));
    }
    SceneMgr* m = &lbl_803D6A08;
    if (m->reservedSlices) MemFree(m->reservedSlices);
    m->reservedSlices = 0;
    m->reservedSizes.n[kBucket_Presorted] = presorted;
    m->reservedSizes.n[kBucket_Normal] = normal;
    m->reservedSizes.n[kBucket_OverOverlay] = overOverlay;
    m->reservedSizes.n[kBucket_Transparent] = transparent;
    m->reservedSizes.n[kBucket_PresortedLate] = presortedLate;
    int count = presorted + normal + transparent + presortedLate + overOverlay;
    if (count) {
        m->reservedSlices = (GP(SceneNode)*)MemAlloc(count * sizeof(SceneNode*), 8);
        if (!m->slices) {
            m->slices = m->reservedSlices;
            m->sizes = m->reservedSizes;
            SceneMgr__LayoutBuckets();
        }
    }
}

// Lets new scenes take as many slices as are reserved.
void SceneMgr__UseReservedBuckets(int on) { lbl_803D6A08.useReserved = on; }

// Is the point outside of all partitions that are not loaded? The last partition is not looked at. Always 1 for a level
// without partitions that have a file of their own.
int SceneMgr__IsOutsidePartitions(Vec3f* point) {
    Scene* scene = SceneMgr__FindSceneByType(kSceneScreen);
    if (!Scene__CullsPartitions(scene)) return 1;
    for (int i = 0; i < scene->partitions->count - 1; i++) {
        ScenePartition* partition = GetPartition(scene, i);
        if (partition->flags & kPartitionLoaded) continue;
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
    RenderStats* stats = &lbl_803D6B0C;
    lbl_803D6B0C.frame++;
    if (stats->sceneCount == 1) {
        stats->total = stats->scenes[0]->stats;
        return;
    }
    memset(&stats->total, 0, sizeof(SceneStats));
    if (stats->sceneCount > 1) {
        for (int i = 0; i < stats->sceneCount; i++) {
            SceneStats* counters = &lbl_803D6B0C.scenes[i]->stats;
            lbl_803D6B0C.total.drawn += counters->drawn;
            lbl_803D6B0C.total.culled += counters->culled;
            lbl_803D6B0C.total.unk_00C += counters->unk_00C;
            lbl_803D6B0C.total.triangles += counters->triangles;
            lbl_803D6B0C.total.clippedTriangles += counters->clippedTriangles;
            lbl_803D6B0C.total.unclippedTriangles += counters->unclippedTriangles;
            lbl_803D6B0C.total.unk_008 += counters->unk_008;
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
    RenderStats* stats = &lbl_803D6B0C;
    stats->scenes[stats->sceneCount++] = scene;
    memset(&scene->stats, 0, sizeof(SceneStats));
}

// Chooses the partitions that Scene__UpdatePartitionVolumes shows (PartitionMode).
void SceneMgr__SetPartitionMode(int mode) { lbl_803D6A08.partitionMode = mode; }

}
