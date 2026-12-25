// Drawing of a scene: sorts its instances by distance into buckets, draws the buckets, the shadows and the particles in
// order, lays a coloured overlay on the picture and chooses the partition volumes that are seen.
#define OWNS_8029BD24
#include "game/functions.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/model.h"
#include "game/offset.h"

// Buckets of a scene. Each is cut into slices by distance, so that its instances are drawn roughly in order.
enum BucketId {
    kBucket_Presorted = 0,          // the instance names its slice
    kBucket_Normal = 1,
    kBucket_OverOverlay = 2,        // can be drawn after the overlay
    kBucket_Transparent = 3,
    kBucket_PresortedLate = 4,
    kBucket_Count = 5
};

// SceneMgr::bucketFilter, for debugging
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
    kPartitions_BlinkAll = 1,       // all of them in four of eight frames
    kPartitions_All = 2,
    kPartitions_DrawBoxes = 3,      // draws the boxes of the volumes that hold the camera, and of their neighbours
    kPartitions_Probe = 4           // as before, around SceneMgr::probe instead of the camera
};

// Bits of Instance::flags that choose a bucket
enum {
    kInstanceTransparent = 0x8,
    kInstanceCullSky = 0x200,       // tested against the sky frustum, which has no far plane
    kInstanceLate = 0x400,
    kInstanceSliceShift = 12,
    kInstanceSliceMask = 0x7000     // number of the slice + 1, 0 for none
};

// Bits of Instance::state
enum {
    kInstanceCrosses = 0x4,         // crosses the frustum
    kInstanceCrosses2 = 0x40,       // the same with the result 2
    kInstanceNoShadow = 0x80        // shadows do not fall on it
};

// The model of the overlay of a scene (Scene::unk_344, unk_348).
#define OVERLAY_VERTICES(s) OFF(GP(VertexBufferRef), s, 0x344)
#define OVERLAY_MODEL(s) OFF(GP(ProcModel), s, 0x348)
// Scene::unk_33C, flags of the overlay
enum {
    kOverlay_BlendMask = 3,         // 1 add, 2 blend mode 9, otherwise normal
    kOverlay_UnderBucket = 0x10,    // kBucket_OverOverlay is drawn after it
    kOverlay_AfterParticles = 0x20
};

// Node of a scene tree.
struct SceneNode {
    GP(Instance) instance;
    GP(SceneNode) child;
    GP(SceneNode) next;
    GP(SceneNode) parent;           // 0x0C
    GP(SceneNode) nextInBucket;     // 0x10
    U32 flags;                      // 0x14
};

struct SceneMgr {
    GP(Scene) records;
    GfxSList<Scene> free;           // 0x04
    GfxSList<Scene> used;           // 0x10
    U16 serial;                     // 0x1C
    S32 count;                      // 0x20
    GP(SceneNode) nodes;            // 0x24
    S32 nodeCount;                  // 0x28
    char unk_2C[0x10];
    GP(Scene) current;              // 0x3C, the scene that is drawn
    GP(GP(SceneNode)) slices;       // 0x40, all slices of the buckets
    S32 sliceCount;                 // 0x44
    GP(GP(SceneNode)) buckets[kBucket_Count];   // 0x48, the first slice of each
    char unk_5C[0x30];
    U32 frame;                      // 0x8C
    S32 partitionMode;              // 0x90, PartitionMode
    U32 bucketFilter;               // 0x94, BucketFilter
    char unk_98[8];
    Vec3f probe;                    // 0xA0
};
OFFSET_CHECK(SceneMgr, current, 0x3C);
OFFSET_CHECK(SceneMgr, buckets, 0x48);
OFFSET_CHECK(SceneMgr, probe, 0xA0);

// Function that is called while a frame is drawn.
struct RenderCallback {
    S32 used;
    GFN(void, func, (void*));
    GP(void) arg;
};
enum {
    kCallback_SceneStart = 1,
    kCallback_SceneDrawn = 2        // after the shadows, before overlay and particles
};

// A partition volume with the list of the volumes that can be seen from it.
struct LinkedVolume : PartitionVolume {
    U32 neighbourCount;             // 0x90
    struct {
        GP(PartitionVolume) volume;
        S32 unk_04;
    } neighbours[1];                // 0x94
};
OFFSET_CHECK(LinkedVolume, neighbours, 0x94);
#define VOLUME_BOX(v) OFF(GP(ObbShape), v, 0x38)
enum { kVolumeSkipped = 1 };        // PartitionVolume::flags: not tested for the camera

extern "C" {
extern SceneMgr lbl_803D6A08;
extern RenderCallback lbl_803D6B98[6];
extern Mtx44 lbl_803D5FF8;          // camera to world, of the scene that is drawn
extern Vec3f lbl_803D5C0C;          // the x axis, a static of Scene__Render
extern S32 lbl_8040603C;            // and its guard
extern F32 lbl_80406064;            // angle of the world x axis in the view, turns the billboards
extern S32 lbl_803D6C28[];          // draw the boxes of the scene tree

int SceneMgr__IsBucketEnabled(int bucket);
void SceneMgr__AddNodeToBucket(SceneNode* node, Instance* instance, int bucket);
void Scene__CreateOverlay(Scene* scene);
void Scene__DrawOverlay(Scene* scene);
void Scene__RenderBucket(Scene* scene, int bucket);
void Scene__UpdatePartitionVolumes(Scene* scene, int useFrustum);
int Scene__GetOverlayFlags(Scene* scene);
void Scene__GetOverlay(Scene* scene, Vec4f* color, U32* flags);
int Scene__HasOverlay(Scene* scene);
void ShadowMgr__ProjectShadows(Scene* scene);

int Frustum_TestInstance(const Vec3f* sphere, const Aabb* box, U8* crossed, S32* unused, int sky) asm("Frustum__IsSphereAndAABBVisible");
int Frustum_TestInstanceIn(const Frustum* frustum, const Vec3f* sphere, const Aabb* box, U8* crossed, S32* unused, int sky)
    asm("Frustum__TestSphereAndAABBIn");
int IsProjectingTexture() asm("ProjectedTexture__IsActive");
int Frustum_TestBox(PartitionVolume* volume, int sky) asm("Frustum__IsAABBVisible");
}

#define VOLUMES(scene) ((DatabaseTable*)(scene)->partitions)
static inline LinkedVolume* GetVolume(DatabaseTable* volumes, int i) { return (LinkedVolume*)dblGetItem(volumes, i); }

// Distance of an instance in front of the camera.
static inline float ViewDepth(const Instance* instance)
{
    return -(lbl_803D5FB8.m[0][2] * instance->mtx.m[3][0] + lbl_803D5FB8.m[1][2] * instance->mtx.m[3][1] +
             lbl_803D5FB8.m[2][2] * instance->mtx.m[3][2] + lbl_803D5FB8.m[3][2]);
}

extern "C" int SceneMgr__IsBucketEnabled(int bucket)
{
    switch (lbl_803D6A08.bucketFilter) {
    case kFilter_All:
    default: return 1;
    case kFilter_Normal: return bucket == kBucket_Normal;
    case kFilter_Transparent: return bucket == kBucket_Transparent;
    case kFilter_Presorted: return bucket == kBucket_Presorted;
    case kFilter_PresortedLate: return bucket == kBucket_PresortedLate;
    case kFilter_OverOverlay: return bucket == kBucket_OverOverlay;
    }
}

// Puts the instance of a node into its bucket if the camera can see it.
extern "C" void SceneMgr__QueueNode(SceneNode* node)
{
    Instance* instance = node->instance;
    if (instance->flags & kInstanceHidden) return;
    U8 crossed;      // always 0: the test does not set it to anything else
    S32 unused;
    if (!Frustum_TestInstance(&instance->center, &instance->box, &crossed, &unused, (instance->flags >> 9) & 1)) {
        if (lbl_803D6A44[0]) lbl_803D6A44[0]->stats.culled++;
        return;
    }
    if (lbl_803D6A44[0]) lbl_803D6A44[0]->stats.drawn++;
    if (crossed) {
        instance->state |= kInstanceCrosses;
        if (crossed == 2) instance->state |= kInstanceCrosses2;
    } else {
        instance->state &= ~(kInstanceCrosses | kInstanceCrosses2);
    }
    // Bit 0 at 0xAA: drawn over the overlay
    if ((OFF(U16, instance, 0xAA) & 1) && Scene__HasOverlay(lbl_803D6A44[0])) {
        SceneMgr__AddNodeToBucket(node, instance, kBucket_OverOverlay);
        return;
    }
    if (instance->flags & kInstanceSliceMask) {
        int slice = ((instance->flags & kInstanceSliceMask) >> kInstanceSliceShift) - 1;
        int bucket = instance->flags & kInstanceLate ? kBucket_PresortedLate : kBucket_Presorted;
        node->nextInBucket = lbl_803D6A08.buckets[bucket][slice];
        lbl_803D6A08.buckets[bucket][slice] = node;
    } else if (instance->flags & kInstanceTransparent) {
        SceneMgr__AddNodeToBucket(node, instance, kBucket_Transparent);
    } else {
        SceneMgr__AddNodeToBucket(node, instance, kBucket_Normal);
    }
}

// Puts a node into the slice of a bucket that belongs to its distance. Billboards count as 1 farther away.
// Scene::lodCount is the number of slices of a bucket, lodScale the depth of a slice.
extern "C" void SceneMgr__AddNodeToBucket(SceneNode* node, Instance* instance, int bucket)
{
    if (lbl_803D6A08.current->lodCount[bucket] == 1) {
        node->nextInBucket = lbl_803D6A08.buckets[bucket][0];
        lbl_803D6A08.buckets[bucket][0] = node;
    } else {
        Vec3f pos = instance->mtx.Pos();
        Vec3f d = lbl_803D6A08.current->pos - pos;
        float dist = d.Length();
        if (*(U32*)instance & (kInstanceBillboardY | kInstanceBillboard)) dist += 1.0f;
        dist /= lbl_803D6A08.current->lodScale[bucket];
        int slice = (int)dist;
        if (slice >= lbl_803D6A08.current->lodCount[bucket]) slice = lbl_803D6A08.current->lodCount[bucket] - 1;
        node->nextInBucket = lbl_803D6A08.buckets[bucket][slice];
        lbl_803D6A08.buckets[bucket][slice] = node;
    }
}

extern "C" void SceneMgr__SetSceneEnabled(unsigned handle, int enabled)
{
    Scene* scene = (Scene*)SceneMgr__GetScene(handle);
    if (scene) scene->enabled = enabled;
}

extern "C" void SceneMgr__SetSceneLocked(unsigned handle, int locked)
{
    Scene* scene = (Scene*)SceneMgr__GetScene(handle);
    if (scene) scene->locked = locked;
}

// Writes the rotated direction and returns it as well.
static inline Vec3f RotateTo(Vec3f& d, const Vec3f& v, const Mtx44& m)
{
    d.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
          v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
          v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return d;
}

// Draws a scene. keepCamera: the caller has set cameraToWorld and pos (mirror images).
extern "C" void Scene__Render(Scene* scene, int keepCamera)
{
    if (!scene->enabled) return;
    if (!scene->root) return;
    Mtx44* cameraToWorld = &scene->cameraToWorld;
    if (!keepCamera) {
        RenderStats__AddScene((char*)scene);
        Matrix__InvertAffine(scene->camera, cameraToWorld);
        scene->pos = cameraToWorld->Pos();
        ReflectionMgr__RenderAll((char*)scene);
    }
    lbl_803D6A44[0] = scene;
    lbl_803D5FB8 = *scene->camera;
    lbl_803D5FF8 = *cameraToWorld;
    if (lbl_803D6B98[kCallback_SceneStart].used) lbl_803D6B98[kCallback_SceneStart].func(lbl_803D6B98[kCallback_SceneStart].arg);
    View* view = &scene->view;
    View__Apply((char*)view);
    View__CopyToDisplay((char*)view);
    if (!lbl_8040603C) {
        lbl_803D5C0C.x = 1.0f;
        lbl_803D5C0C.y = 0.0f;
        lbl_803D5C0C.z = 0.0f;
        lbl_8040603C = 1;
    }
    Vec3f xAxis;
    RotateTo(xAxis, lbl_803D5C0C, lbl_803D5FB8);
    lbl_80406064 = Atan2(Z(xAxis), X(xAxis));

    Frustum* frustum = &scene->view.frustum;
    Frustum__TransformToWorld(frustum, &lbl_803D5FF8);
    memset(lbl_803D6A08.slices, 0, lbl_803D6A08.sliceCount * 4);
    SceneTree__SetFrustum(scene->root, (int)frustum);
    Frustum__SetCurrent(frustum);
    Scene__UpdatePartitionVolumes(scene, 1);
    Distort__UpdateAll(&lbl_803D5FB8);
    Profiler__Start(PROFILE_WALK_SCENE_TREE);
    SceneTree__Render(scene->root);
    Profiler__Stop(PROFILE_WALK_SCENE_TREE);

    HwLight__UpdateViewPositions();
    RenderState__MarkAllDirty();
    RenderState__SetDefaults();
    Profiler__Start(PROFILE_RENDER_BUCKETS);
    Scene__RenderBucket(scene, kBucket_Presorted);
    Scene__RenderBucket(scene, kBucket_Normal);
    if (Scene__HasOverlay(scene) && !(Scene__GetOverlayFlags(scene) & kOverlay_UnderBucket)) Scene__RenderBucket(scene, kBucket_OverOverlay);
    Scene__RenderBucket(scene, kBucket_Transparent);
    Scene__RenderBucket(scene, kBucket_PresortedLate);
    Profiler__Stop(PROFILE_RENDER_BUCKETS);
    Profiler__Start(PROFILE_RENDER_SHADOWS);
    ShadowMgr__ProjectShadows(scene);
    Profiler__Stop(PROFILE_RENDER_SHADOWS);
    if (lbl_803D6B98[kCallback_SceneDrawn].used) lbl_803D6B98[kCallback_SceneDrawn].func(lbl_803D6B98[kCallback_SceneDrawn].arg);

    if (Scene__HasOverlay(scene) && !(Scene__GetOverlayFlags(scene) & kOverlay_AfterParticles)) {
        Scene__DrawOverlay(scene);
        if (Scene__GetOverlayFlags(scene) & kOverlay_UnderBucket) Scene__RenderBucket(scene, kBucket_OverOverlay);
    }
    Profiler__Start(PROFILE_PARTICLE_RENDER);
    ParticleMgr__Render(scene);
    SwooshStreak__RenderAll();
    Profiler__Stop(PROFILE_PARTICLE_RENDER);
    if (Scene__HasOverlay(scene) && (Scene__GetOverlayFlags(scene) & kOverlay_AfterParticles)) {
        Scene__DrawOverlay(scene);
        if (Scene__GetOverlayFlags(scene) & kOverlay_UnderBucket) Scene__RenderBucket(scene, kBucket_OverOverlay);
    }
    SceneLights__RenderProjectedLights(scene);

    RenderState__Unlock(0);
    RenderState__SetDefaults();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Load(&lbl_803D5FB8);
    DebugDraw__Flush();
    fn_802B8D50();
    if (lbl_803D6C28[0]) {
        MatrixStack__Select(kMatrixStack_Model);
        MatrixStack__Load(&lbl_803D5FB8);
        SceneTree__DebugDrawBounds(scene->root);
    }
    SceneTree__SetFrustum(scene->root, 0);
}

// Frees the overlay.
extern "C" void Scene__FreeOverlay(Scene* scene)
{
    if (OVERLAY_VERTICES(scene)) {
        SwooshStreak__DestroyResource(OVERLAY_VERTICES(scene), 3);   // the destructor of VertexBufferRef
        OVERLAY_VERTICES(scene) = 0;
    }
    if (OVERLAY_MODEL(scene)) {
        delete OVERLAY_MODEL(scene);
        OVERLAY_MODEL(scene) = 0;
    }
}

static inline void SetPos(VertexBufferRef* v, int i, float x, float y, float z)
{
    Vec3f& p = v->Pos(i);
    p.x = x;
    p.y = y;
    p.z = z;
}
static inline void SetTexCoord(VertexBufferRef* v, int i, float s, float t)
{
    Vec2f& c = v->TexCoord(i);
    c.x = s;
    c.y = t;
}

// Makes the overlay: a rectangle over the whole screen.
extern "C" void Scene__CreateOverlay(Scene* scene)
{
    if (!OVERLAY_VERTICES(scene)) {
        OVERLAY_VERTICES(scene) = (VertexBufferRef*)VertexBufferRef__ctor(operator new(sizeof(VertexBufferRef)));
        OVERLAY_MODEL(scene) = (ProcModel*)ProcModel__Construct(operator new(sizeof(ProcModel)));
        U32 texCoordType[8];
        memset(texCoordType, 0, sizeof(texCoordType));
        texCoordType[0] = 2;
        VertexBufferRef__Create(OVERLAY_VERTICES(scene), 4, 1, texCoordType);
        ProcModel__AllocateGeometry(OVERLAY_MODEL(scene), 0);
        ProcModel__SetVertices(OVERLAY_MODEL(scene), OVERLAY_VERTICES(scene));
        U16 strip[4] = { 0, 1, 2, 3 };
        ProcModel__AddStrip(OVERLAY_MODEL(scene), strip, 4);
        VertexBufferRef__BeginWrite(OVERLAY_VERTICES(scene));
        SetTexCoord(OVERLAY_VERTICES(scene), 0, 0.0f, 0.0f);
        SetTexCoord(OVERLAY_VERTICES(scene), 1, 1.0f, 0.0f);
        SetTexCoord(OVERLAY_VERTICES(scene), 2, 0.0f, 1.0f);
        SetTexCoord(OVERLAY_VERTICES(scene), 3, 1.0f, 1.0f);
        SetPos(OVERLAY_VERTICES(scene), 0, -1.0f, -1.0f, -1.0f);
        SetPos(OVERLAY_VERTICES(scene), 1, 1.0f, -1.0f, -1.0f);
        SetPos(OVERLAY_VERTICES(scene), 2, -1.0f, 1.0f, -1.0f);
        SetPos(OVERLAY_VERTICES(scene), 3, 1.0f, 1.0f, -1.0f);
        VertexBufferRef__Flush(OVERLAY_VERTICES(scene));
    }
}

// Draws the overlay over the picture.
extern "C" void Scene__DrawOverlay(Scene* scene)
{
    Vec4f color;
    U32 flags;
    Scene__CreateOverlay(scene);
    Scene__GetOverlay(scene, &color, &flags);
    int blend;
    switch (flags & kOverlay_BlendMask) {
    case 1: blend = kBlend_Add; break;
    case 2: blend = 9; break;
    case 0: blend = kBlend_Alpha; break;
    case 3: blend = kBlend_Alpha; break;
    default: blend = kBlend_Alpha; break;
    }
    ProcModel__SetLayer(OVERLAY_MODEL(scene), 0, (S16)TextureMgr__GetDefaultTexture(), 1, 0, 0, 0, blend);
    Color bytes;
    bytes.Set(color);
    U32 word = bytes.Word();
    VertexBufferRef__BeginWrite(OVERLAY_VERTICES(scene));
    OVERLAY_VERTICES(scene)->SetColor(0, word);
    OVERLAY_VERTICES(scene)->SetColor(1, word);
    OVERLAY_VERTICES(scene)->SetColor(2, word);
    OVERLAY_VERTICES(scene)->SetColor(3, word);
    VertexBufferRef__Flush(OVERLAY_VERTICES(scene));
    Mtx44 identity;
    identity.SetIdentity();
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Change(kRenderState_DepthTest, 0);
    ProcModel__DrawWithTextureMatrices(OVERLAY_MODEL(scene), &identity, &identity, &identity, 0);
    RenderState__Change(kRenderState_DepthWrite, 1);
    RenderState__Change(kRenderState_Lighting, 1);
    RenderState__Change(kRenderState_DepthTest, 1);
}

// Draws the instances of a bucket: slices from far to near, or from near to far if lodMode is 1.
extern "C" void Scene__RenderBucket(Scene* scene, int bucket)
{
    if (SceneMgr__IsBucketEnabled(bucket)) {
        int start, end, step;
        switch (scene->lodMode[bucket]) {
        case 0:
        default:
            start = scene->lodCount[bucket] - 1;
            end = -1;
            step = -1;
            break;
        case 1:
            start = 0;
            end = scene->lodCount[bucket];
            step = 1;
            break;
        }
        for (int i = start; i != end; i += step) {
            for (SceneNode* node = lbl_803D6A08.buckets[bucket][i]; node; node = node->nextInBucket) {
                Instance* instance = node->instance;
                RenderInstance__Draw(instance, ViewDepth(instance));
            }
        }
    }
}

// Draws the instances of a bucket that a projected light or shadow falls on: those in `frustum` (0 for all), without `skip`.
extern "C" void Scene__RenderBucketCulled(Scene* scene, int bucket, const Frustum* frustum, Instance* skip)
{
    if (!SceneMgr__IsBucketEnabled(bucket)) return;
    int i, end, step;
    switch (scene->lodMode[bucket]) {
    case 0:
    default:
        i = scene->lodCount[bucket] - 1;
        end = -1;
        step = -1;
        break;
    case 1:
        i = 0;
        end = scene->lodCount[bucket];
        step = 1;
        break;
    }
    for (; i != end; i += step) {
        SceneNode* next = lbl_803D6A08.buckets[bucket][i];
        while (next) {
            SceneNode* node = next;
            next = next->nextInBucket;
            Instance* instance = node->instance;
            if (instance == skip) continue;
            if (lbl_803D6D1C.active && (instance->state & kInstanceNoShadow)) continue;
            int seen = 1;
            if (frustum) seen = Frustum_TestInstanceIn(frustum, &instance->center, &instance->box, 0, 0, (instance->flags >> 9) & 1);
            if (!seen) continue;
            // The texture coordinates come from the place in the world, so the texture matrix needs the place of the instance.
            if (IsProjectingTexture()) {
                TextureStageState__SelectStage(0);
                MatrixStack__Select(kMatrixStack_Texture);
                MatrixStack__Push();
                MatrixStack__MultMatrix(&instance->mtx);
            }
            RenderInstance__Draw(instance, ViewDepth(instance));
            if (IsProjectingTexture()) {
                TextureStageState__SelectStage(0);
                MatrixStack__Select(kMatrixStack_Texture);
                MatrixStack__Pop();
            }
        }
    }
}

// Debugging: all volumes are shown.
static inline int ShowAllVolumes()
{
    int show = 0;
    switch (lbl_803D6A08.partitionMode) {
    case kPartitions_BlinkAll: show = (lbl_803D6A08.frame >> 2) & 1; break;
    case kPartitions_All: show = 1; break;
    }
    return show;
}

// Turns on the partition volumes that hold the camera and their neighbours, and the others off. If the camera is in none,
// those in the frustum are used if useFrustum is set.
extern "C" void Scene__UpdatePartitionVolumes(Scene* scene, int useFrustum)
{
    if (!scene->partitions) return;
    int i;
    for (i = 0; i < VOLUMES(scene)->count; i++) PartitionVolume__SetActive(GetVolume(VOLUMES(scene), i), 0);
    if (ShowAllVolumes()) {
        if (scene->cullPartitions) {
            Frustum__SetCurrent(&scene->view.frustum);
            for (i = 0; i < VOLUMES(scene)->count; i++) {
                LinkedVolume* volume = GetVolume(VOLUMES(scene), i);
                if (Frustum_TestBox(volume, 0)) PartitionVolume__SetActive(volume, 1);
            }
        } else {
            for (i = 0; i < VOLUMES(scene)->count; i++) PartitionVolume__SetActive(GetVolume(VOLUMES(scene), i), 1);
        }
    }
    int found = 0;
    // The last volume is left out.
    for (i = 0; i < VOLUMES(scene)->count - 1; i++) {
        LinkedVolume* volume = GetVolume(VOLUMES(scene), i);
        if (volume->flags & kVolumeSkipped) continue;
        int inside = VOLUME_BOX(volume)->Contains(scene->pos);
        if (lbl_803D6A08.partitionMode == kPartitions_Probe) {
            inside = VOLUME_BOX(volume)->Contains(lbl_803D6A08.probe);
            DebugDraw__Point_801BDB48(&lbl_803D6A08.probe, 6, 0.2f);
        }
        if (inside) {
            PartitionVolume__SetActive(volume, 1);
            found = 1;
            if (lbl_803D6A08.partitionMode > kPartitions_All) PartitionVolume__DebugDrawBox((char*)volume, 6);
            for (unsigned j = 0; j < volume->neighbourCount; j++) {
                PartitionVolume__SetActive(volume->neighbours[j].volume, 1);
                if (lbl_803D6A08.partitionMode > kPartitions_All) PartitionVolume__DebugDrawBox((char*)volume->neighbours[j].volume, 5);
            }
        }
    }
    if (!found && useFrustum) {
        Frustum__SetCurrent(&scene->view.frustum);
        for (i = 0; i < VOLUMES(scene)->count; i++) {
            LinkedVolume* volume = GetVolume(VOLUMES(scene), i);
            if (Frustum_TestBox(volume, 0)) PartitionVolume__SetActive(volume, 1);
        }
    }
}

extern "C" int Scene__CullsPartitions(Scene* scene) { return scene->cullPartitions; }

// Sets the overlay: a colour over the whole picture, nothing if its alpha is 0.
extern "C" void Scene__SetOverlay(Scene* scene, const Vec4f* color, int flags)
{
    scene->unk_32C = *color;
    scene->unk_33C = flags;
    float none = 0.0f;
    scene->unk_340 = color->w != none;
}

extern "C" int Scene__GetOverlayFlags(Scene* scene) { return scene->unk_33C; }

extern "C" void Scene__GetOverlay(Scene* scene, Vec4f* color, U32* flags)
{
    *color = scene->unk_32C;
    *flags = scene->unk_33C;
}

extern "C" int Scene__HasOverlay(Scene* scene) { return scene->unk_340; }
