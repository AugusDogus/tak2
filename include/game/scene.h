#ifndef GAME_SCENE_H
#define GAME_SCENE_H
// The manager of the scenes, the trees of instances they draw, and the counters of a frame.
#include "port/types.h"
#include "game/camera.h"                 // Scene, SceneStats, Frustum
#include "game/check.h"
#include "game/gfx.h"
#include "game/model.h"

// SceneNode::flags
enum SceneNodeFlag {
    kSceneNode_Instance = 0,
    kSceneNode_Group = 1,                // of the nodes of a partition, with a box
    kSceneNode_KindMask = 3,             // the other two kinds are not drawn themselves
    kSceneNode_Done = 0x10000000,        // scenes can share a tree: mark of the loops over all scenes
    kSceneNode_Sky = 0x20000000,         // tested against the frustum of the sky
    kSceneNode_Hidden = 0x40000000,
    kSceneNode_Used = 0x80000000
};

// Node in the tree of a scene (name from the recovered function names). An instance has a node in each tree it is in.
struct SceneNode {
    union {
        GP(Instance) instance;
        GP(Aabb) bounds;                 // of a group: its own box
        S32 index;                       // of the instance in its table, before SceneTree__Relocate
    };
    GP(SceneNode) child;                 // 0x04, the first one
    GP(SceneNode) next;                  // 0x08, next child of the parent
    GP(SceneNode) parent;                // 0x0C
    GP(SceneNode) nextInBucket;          // 0x10
    U32 flags;                           // 0x14, SceneNodeFlag

    int Visible() const { return (flags & kSceneNode_Hidden) == 0; }
    int Kind() const { return flags & kSceneNode_KindMask; }
};
SIZE_CHECK(SceneNode, 0x18);

// Node of a scene tree in a level file (kChunkSceneTree) that has a box around its children. The links of the nodes in the file are
// offsets from the start of the tree, -1 for none.
struct SceneGroupNode : SceneNode {
    Aabb box;                            // 0x18
};
SIZE_CHECK(SceneGroupNode, 0x30);

// Buckets of a scene, drawn one after the other. Each is cut into slices by distance, so that its instances are drawn
// roughly in order.
enum BucketId {
    kBucket_Presorted = 0,               // the instance names its slice
    kBucket_Normal = 1,
    kBucket_OverOverlay = 2,             // can be drawn after the overlay
    kBucket_Transparent = 3,             // drawn from far to near
    kBucket_PresortedLate = 4,
    kBucket_Count = 5
};

// SceneMgr::bucketFilter, for debugging: draws only one bucket.
enum BucketFilter {
    kFilter_All = 0,
    kFilter_Normal = 1,
    kFilter_Transparent = 2,
    kFilter_Presorted = 3,
    kFilter_PresortedLate = 4,
    kFilter_OverOverlay = 5
};

// SceneMgr::partitionMode, for debugging
enum PartitionMode {
    kPartitions_Seen = 0,
    kPartitions_BlinkAll = 1,            // all of them in four of eight frames
    kPartitions_All = 2,
    kPartitions_DrawBoxes = 3,           // draws the boxes of the volumes that hold the camera, and of their neighbours
    kPartitions_Probe = 4                // as before, around SceneMgr::probe instead of the camera
};

// Number of slices of each bucket.
struct BucketSizes {
    S32 n[kBucket_Count];
};

// All scenes (name as in the recovered function names).
struct SceneMgr {
    GP(Scene) records;
    GfxSList<Scene> free;                // 0x04
    GfxSList<Scene> used;                // 0x10
    U16 serial;                          // 0x1C
    S32 count;                           // 0x20, of records
    GP(SceneNode) nodes;                 // 0x24
    S32 nodeCount;                       // 0x28
    S32 drawing;                         // 0x2C, 0: SceneMgr__RenderAll does nothing
    S32 attaching;                       // 0x30, 0: no instances are added
    S32 usePartitions;                   // 0x34
    GP(Scene) iterator;                  // 0x38, of SceneMgr__NextFrustum
    GP(Scene) current;                   // 0x3C, the scene that is drawn
    GP(GP(SceneNode)) slices;            // 0x40, the slices of all buckets
    S32 sliceCount;                      // 0x44
    GP(GP(SceneNode)) buckets[kBucket_Count];    // 0x48, the first slice of each
    BucketSizes sizes;                   // 0x5C
    GP(GP(SceneNode)) reservedSlices;    // 0x70, used when `slices` is given up
    BucketSizes reservedSizes;           // 0x74
    S32 useReserved;                     // 0x88, new scenes take reservedSizes
    S32 frame;                           // 0x8C, number of the frame, compare InstanceInfo::drawnFrame
    S32 partitionMode;                   // 0x90, PartitionMode
    U32 bucketFilter;                    // 0x94, BucketFilter
    char unk_98[8];
    Vec3f probe;                         // 0xA0
};
SIZE_CHECK(SceneMgr, 0xAC);
OFFSET_CHECK(SceneMgr, current, 0x3C);
OFFSET_CHECK(SceneMgr, buckets, 0x48);
OFFSET_CHECK(SceneMgr, reservedSlices, 0x70);
OFFSET_CHECK(SceneMgr, frame, 0x8C);
OFFSET_CHECK(SceneMgr, probe, 0xA0);

// Counters of the renderer (name from the recovered function names).
struct RenderStats {
    S32 frame;
    GP(Scene) scenes[10];                // 0x04, drawn in this frame
    SceneStats total;                    // 0x2C
    S32 sceneCount;                      // 0x88
};
SIZE_CHECK(RenderStats, 0x8C);
OFFSET_CHECK(RenderStats, total, 0x2C);

// Entry of the pool of view volumes.
struct PooledFrustum {
    GP(PooledFrustum) next;
    Frustum frustum;                     // 0x04
};
SIZE_CHECK(PooledFrustum, 0x1D8);

extern "C" {
extern SceneMgr gSceneMgr;            // the scene manager
extern RenderStats gRenderStats;         // the counters of the renderer
extern F32 gBillboardYaw;                 // angle of the world x axis in the view, turns the billboards
}

#endif
