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
extern Vec3f lbl_803D5C0C;          // the x axis, a static of fn_8029C0F8
extern S32 lbl_8040603C;            // and its guard
extern F32 lbl_80406064;            // angle of the world x axis in the view, turns the billboards
extern S32 lbl_803D6C28[];          // draw the boxes of the scene tree

int SceneMgr__IsBucketEnabled(int bucket);
void fn_8029BF38(SceneNode* node, Instance* instance, int bucket);
void fn_8029C6AC(Scene* scene);
void fn_8029C8A4(Scene* scene);
void fn_8029CAF4(Scene* scene, int bucket);
void fn_8029CDB4(Scene* scene, int useFrustum);
int fn_8029D2A8(Scene* scene);
void fn_8029D2B0(Scene* scene, Vec4f* color, U32* flags);
int fn_8029D2E0(Scene* scene);
void fn_8029E374(Scene* scene);

int Frustum_TestInstance(const Vec3f* sphere, const Aabb* box, U8* crossed, S32* unused, int sky) asm("fn_802720B4");
int Frustum_TestInstanceIn(const Frustum* frustum, const Vec3f* sphere, const Aabb* box, U8* crossed, S32* unused, int sky)
    asm("Frustum__TestSphereAndAABBIn");
int IsProjectingTexture() asm("fn_802993EC");
int Frustum_TestBox(PartitionVolume* volume, int sky) asm("fn_80271F2C");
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
extern "C" void fn_8029BDBC(SceneNode* node)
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
    if ((OFF(U16, instance, 0xAA) & 1) && fn_8029D2E0(lbl_803D6A44[0])) {
        fn_8029BF38(node, instance, kBucket_OverOverlay);
        return;
    }
    if (instance->flags & kInstanceSliceMask) {
        int slice = ((instance->flags & kInstanceSliceMask) >> kInstanceSliceShift) - 1;
        int bucket = instance->flags & kInstanceLate ? kBucket_PresortedLate : kBucket_Presorted;
        node->nextInBucket = lbl_803D6A08.buckets[bucket][slice];
        lbl_803D6A08.buckets[bucket][slice] = node;
    } else if (instance->flags & kInstanceTransparent) {
        fn_8029BF38(node, instance, kBucket_Transparent);
    } else {
        fn_8029BF38(node, instance, kBucket_Normal);
    }
}

// Puts a node into the slice of a bucket that belongs to its distance. Billboards count as 1 farther away.
// Scene::lodCount is the number of slices of a bucket, lodScale the depth of a slice.
extern "C" void fn_8029BF38(SceneNode* node, Instance* instance, int bucket)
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

extern "C" void fn_8029C088(unsigned handle, int enabled)
{
    Scene* scene = (Scene*)fn_8029ABE0(handle);
    if (scene) scene->enabled = enabled;
}

extern "C" void fn_8029C0C0(unsigned handle, int locked)
{
    Scene* scene = (Scene*)fn_8029ABE0(handle);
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
extern "C" void fn_8029C0F8(Scene* scene, int keepCamera)
{
    if (!scene->enabled) return;
    if (!scene->root) return;
    Mtx44* cameraToWorld = &scene->cameraToWorld;
    if (!keepCamera) {
        fn_8029BCC8((char*)scene);
        fn_8020E6CC(scene->camera, cameraToWorld);
        scene->pos = cameraToWorld->Pos();
        ReflectionMgr__RenderAll((char*)scene);
    }
    lbl_803D6A44[0] = scene;
    lbl_803D5FB8 = *scene->camera;
    lbl_803D5FF8 = *cameraToWorld;
    if (lbl_803D6B98[kCallback_SceneStart].used) lbl_803D6B98[kCallback_SceneStart].func(lbl_803D6B98[kCallback_SceneStart].arg);
    View* view = &scene->view;
    View__Apply((char*)view);
    fn_802B6ECC((char*)view);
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
    fn_80270A7C(frustum, &lbl_803D5FF8);
    memset(lbl_803D6A08.slices, 0, lbl_803D6A08.sliceCount * 4);
    fn_80281FDC(scene->root, (int)frustum);
    fn_802720AC(frustum);
    fn_8029CDB4(scene, 1);
    fn_80309520(&lbl_803D5FB8);
    Profiler_Start(PROFILE_WALK_SCENE_TREE);
    SceneTree__Render(scene->root);
    Profiler_Stop(PROFILE_WALK_SCENE_TREE);

    fn_802BB2BC();
    fn_802B1CE8();
    RenderState__SetDefaults();
    Profiler_Start(PROFILE_RENDER_BUCKETS);
    fn_8029CAF4(scene, kBucket_Presorted);
    fn_8029CAF4(scene, kBucket_Normal);
    if (fn_8029D2E0(scene) && !(fn_8029D2A8(scene) & kOverlay_UnderBucket)) fn_8029CAF4(scene, kBucket_OverOverlay);
    fn_8029CAF4(scene, kBucket_Transparent);
    fn_8029CAF4(scene, kBucket_PresortedLate);
    Profiler_Stop(PROFILE_RENDER_BUCKETS);
    Profiler_Start(PROFILE_RENDER_SHADOWS);
    fn_8029E374(scene);
    Profiler_Stop(PROFILE_RENDER_SHADOWS);
    if (lbl_803D6B98[kCallback_SceneDrawn].used) lbl_803D6B98[kCallback_SceneDrawn].func(lbl_803D6B98[kCallback_SceneDrawn].arg);

    if (fn_8029D2E0(scene) && !(fn_8029D2A8(scene) & kOverlay_AfterParticles)) {
        fn_8029C8A4(scene);
        if (fn_8029D2A8(scene) & kOverlay_UnderBucket) fn_8029CAF4(scene, kBucket_OverOverlay);
    }
    Profiler_Start(PROFILE_PARTICLE_RENDER);
    fn_8028E024(scene);
    SwooshStreak__RenderAll();
    Profiler_Stop(PROFILE_PARTICLE_RENDER);
    if (fn_8029D2E0(scene) && (fn_8029D2A8(scene) & kOverlay_AfterParticles)) {
        fn_8029C8A4(scene);
        if (fn_8029D2A8(scene) & kOverlay_UnderBucket) fn_8029CAF4(scene, kBucket_OverOverlay);
    }
    SceneLights__RenderProjectedLights(scene);

    fn_802B1D44(0);
    RenderState__SetDefaults();
    fn_802BA2C4(kMatrixStack_Model);
    MatrixStack__Load(&lbl_803D5FB8);
    fn_802B56C4();
    fn_802B8D50();
    if (lbl_803D6C28[0]) {
        fn_802BA2C4(kMatrixStack_Model);
        MatrixStack__Load(&lbl_803D5FB8);
        SceneTree__DebugDrawBounds(scene->root);
    }
    fn_80281FDC(scene->root, 0);
}

// Frees the overlay.
extern "C" void fn_8029C638(Scene* scene)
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
extern "C" void fn_8029C6AC(Scene* scene)
{
    if (!OVERLAY_VERTICES(scene)) {
        OVERLAY_VERTICES(scene) = (VertexBufferRef*)fn_802C0BCC(operator new(sizeof(VertexBufferRef)));
        OVERLAY_MODEL(scene) = (ProcModel*)ProcModel__Construct(operator new(sizeof(ProcModel)));
        U32 texCoordType[8];
        memset(texCoordType, 0, sizeof(texCoordType));
        texCoordType[0] = 2;
        VertexBufferRef__Create(OVERLAY_VERTICES(scene), 4, 1, texCoordType);
        ProcModel__AllocateGeometry(OVERLAY_MODEL(scene), 0);
        fn_802BDD68(OVERLAY_MODEL(scene), OVERLAY_VERTICES(scene));
        U16 strip[4] = { 0, 1, 2, 3 };
        fn_802BDA0C(OVERLAY_MODEL(scene), strip, 4);
        fn_802C0C7C(OVERLAY_VERTICES(scene));
        SetTexCoord(OVERLAY_VERTICES(scene), 0, 0.0f, 0.0f);
        SetTexCoord(OVERLAY_VERTICES(scene), 1, 1.0f, 0.0f);
        SetTexCoord(OVERLAY_VERTICES(scene), 2, 0.0f, 1.0f);
        SetTexCoord(OVERLAY_VERTICES(scene), 3, 1.0f, 1.0f);
        SetPos(OVERLAY_VERTICES(scene), 0, -1.0f, -1.0f, -1.0f);
        SetPos(OVERLAY_VERTICES(scene), 1, 1.0f, -1.0f, -1.0f);
        SetPos(OVERLAY_VERTICES(scene), 2, -1.0f, 1.0f, -1.0f);
        SetPos(OVERLAY_VERTICES(scene), 3, 1.0f, 1.0f, -1.0f);
        fn_802C0E3C(OVERLAY_VERTICES(scene));
    }
}

// Draws the overlay over the picture.
extern "C" void fn_8029C8A4(Scene* scene)
{
    Vec4f color;
    U32 flags;
    fn_8029C6AC(scene);
    fn_8029D2B0(scene, &color, &flags);
    int blend;
    switch (flags & kOverlay_BlendMask) {
    case 1: blend = kBlend_Add; break;
    case 2: blend = 9; break;
    case 0: blend = kBlend_Alpha; break;
    case 3: blend = kBlend_Alpha; break;
    default: blend = kBlend_Alpha; break;
    }
    fn_802BDD70(OVERLAY_MODEL(scene), 0, (S16)fn_802B85E0(), 1, 0, 0, 0, blend);
    Color bytes;
    bytes.Set(color);
    U32 word = bytes.Word();
    fn_802C0C7C(OVERLAY_VERTICES(scene));
    OVERLAY_VERTICES(scene)->SetColor(0, word);
    OVERLAY_VERTICES(scene)->SetColor(1, word);
    OVERLAY_VERTICES(scene)->SetColor(2, word);
    OVERLAY_VERTICES(scene)->SetColor(3, word);
    fn_802C0E3C(OVERLAY_VERTICES(scene));
    Mtx44 identity;
    identity.SetIdentity();
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Change(kRenderState_DepthTest, 0);
    fn_802BE39C(OVERLAY_MODEL(scene), &identity, &identity, &identity, 0);
    RenderState__Change(kRenderState_DepthWrite, 1);
    RenderState__Change(kRenderState_Lighting, 1);
    RenderState__Change(kRenderState_DepthTest, 1);
}

// Draws the instances of a bucket: slices from far to near, or from near to far if lodMode is 1.
extern "C" void fn_8029CAF4(Scene* scene, int bucket)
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
                fn_80276990(instance, ViewDepth(instance));
            }
        }
    }
}

// Draws the instances of a bucket that a projected light or shadow falls on: those in `frustum` (0 for all), without `skip`.
extern "C" void fn_8029CBFC(Scene* scene, int bucket, const Frustum* frustum, Instance* skip)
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
                fn_802B23A0(0);
                fn_802BA2C4(kMatrixStack_Texture);
                MatrixStack__Push();
                MatrixStack__MultMatrix(&instance->mtx);
            }
            fn_80276990(instance, ViewDepth(instance));
            if (IsProjectingTexture()) {
                fn_802B23A0(0);
                fn_802BA2C4(kMatrixStack_Texture);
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
extern "C" void fn_8029CDB4(Scene* scene, int useFrustum)
{
    if (!scene->partitions) return;
    int i;
    for (i = 0; i < VOLUMES(scene)->count; i++) PartitionVolume__SetActive(GetVolume(VOLUMES(scene), i), 0);
    if (ShowAllVolumes()) {
        if (scene->cullPartitions) {
            fn_802720AC(&scene->view.frustum);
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
            fn_801BDB48(&lbl_803D6A08.probe, 6, 0.2f);
        }
        if (inside) {
            PartitionVolume__SetActive(volume, 1);
            found = 1;
            if (lbl_803D6A08.partitionMode > kPartitions_All) fn_8028308C((char*)volume, 6);
            for (unsigned j = 0; j < volume->neighbourCount; j++) {
                PartitionVolume__SetActive(volume->neighbours[j].volume, 1);
                if (lbl_803D6A08.partitionMode > kPartitions_All) fn_8028308C((char*)volume->neighbours[j].volume, 5);
            }
        }
    }
    if (!found && useFrustum) {
        fn_802720AC(&scene->view.frustum);
        for (i = 0; i < VOLUMES(scene)->count; i++) {
            LinkedVolume* volume = GetVolume(VOLUMES(scene), i);
            if (Frustum_TestBox(volume, 0)) PartitionVolume__SetActive(volume, 1);
        }
    }
}

extern "C" int fn_8029D254(Scene* scene) { return scene->cullPartitions; }

// Sets the overlay: a colour over the whole picture, nothing if its alpha is 0.
extern "C" void fn_8029D25C(Scene* scene, const Vec4f* color, int flags)
{
    scene->unk_32C = *color;
    scene->unk_33C = flags;
    float none = 0.0f;
    scene->unk_340 = color->w != none;
}

extern "C" int fn_8029D2A8(Scene* scene) { return scene->unk_33C; }

extern "C" void fn_8029D2B0(Scene* scene, Vec4f* color, U32* flags)
{
    *color = scene->unk_32C;
    *flags = scene->unk_33C;
}

extern "C" int fn_8029D2E0(Scene* scene) { return scene->unk_340; }
