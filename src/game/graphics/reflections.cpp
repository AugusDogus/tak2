// Mirrors: the instances that show a reflection, and the drawing of the mirrored view into their textures.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/camera.h"
#include "game/gfx.h"

extern "C" {
extern S32 lbl_80406028, lbl_8040602C;      // guards of the next two
extern Scene gSavedScene;                  // copy of the scene that is drawn
extern Mtx44 gMirroredCamera;                  // the mirrored camera
void CopyFramebuffer() asm("TexBind__CopyFramebuffer");      // to the texture given to TexBind__BeginRenderTarget
}

// Sets up the manager with room for `count` mirrors.
extern "C" void ReflectionMgr__Init(int count)
{
    memset(&gReflectionMgr, 0, sizeof(ReflectionMgr));
    gReflectionMgr.count = count;
    gReflectionMgr.records = (Reflection*)MemAlloc(count * sizeof(Reflection), 8);
    SList__Init(&gReflectionMgr.free, 0);
    SList__LinkArray(&gReflectionMgr.free, gReflectionMgr.records, gReflectionMgr.count, sizeof(Reflection));
    SList__Init(&gReflectionMgr.used, 0);
    for (Reflection* r = gReflectionMgr.free.head; r; r = r->next) r->handle.id = 0;
    gReflectionMgr.enabled = 1;
}

extern "C" void ReflectionMgr__Reset()
{
    ReflectionMgr__FreeAll();
    for (Reflection* r = gReflectionMgr.free.head; r; r = r->next) r->handle.id = 0;
    gReflectionMgr.enabled = 1;
}

// Frees everything the manager has.
extern "C" void ReflectionMgr__Shutdown()
{
    ReflectionMgr__FreeAll();
    ReflectionMgr* mgr = &gReflectionMgr;
    if (mgr->records) MemFree(mgr->records);
    memset(mgr, 0, sizeof(ReflectionMgr));
}

// Makes an instance a mirror that shows its reflection in `texture`. The mirror is the xy plane of the instance, the middles
// of its edges come from the box of the model. Returns the handle, 0 if there is no room.
extern "C" int ReflectionMgr__AddInstance(Instance* inst, U16 texture)
{
    Reflection* r = ReflectionMgr__AllocEntry();
    if (!r) return 0;
    r->instance = inst;
    r->texture = texture;
    Vec3f forward(0.0f, 0.0f, 1.0f);
    // The translation is added to the normal too, so it is right only near the origin of the world.
    r->normal = inst->mtx.Transform(forward);
    Vec3f pos;
    pos = inst->mtx.Pos();
    r->dist = -(r->normal * pos).Sum();
    r->pos = inst->center;
    r->right = inst->model->center;
    r->right.x = inst->model->box.hi.x;
    r->left = inst->model->center;
    r->left.x = inst->model->box.lo.x;
    r->top = inst->model->center;
    SetY(r->top, inst->model->box.hi.y);
    r->bottom = inst->model->center;
    SetY(r->bottom, inst->model->box.lo.y);
    r->right = inst->mtx.Transform(r->right);
    r->left = inst->mtx.Transform(r->left);
    r->top = inst->mtx.Transform(r->top);
    r->bottom = inst->mtx.Transform(r->bottom);
    r->width = TexBind__GetWidth(texture);
    r->height = TexBind__GetHeight(texture);
    SList__PushFront(&gReflectionMgr.used, r);
    return r->handle.id;
}

extern "C" void ReflectionMgr__FreeEntry(unsigned handle)
{
    ReflectionMgr* mgr = &gReflectionMgr;
    Reflection* r = &mgr->records[handle >> 16];
    if (r->handle.id == handle) {
        r->handle.id = 0;
        SList__Remove(&mgr->used, r);
        SList__PushFront(&mgr->free, r);
    }
}

extern "C" void ReflectionMgr__FreeAll()
{
    while (gReflectionMgr.used.head) ReflectionMgr__FreeEntry(gReflectionMgr.used.head->handle.id);
}

// Draws all mirrors that the scene shows.
extern "C" void ReflectionMgr__RenderAll(Scene* scene)
{
    ReflectionMgr* mgr = &gReflectionMgr;
    if (mgr->enabled && mgr->used.head) {
        Frustum__TransformToWorld(&scene->view.frustum, &scene->cameraToWorld);
        for (Reflection* r = mgr->used.head; r; r = r->next) ReflectionMgr__RenderEntry(r, scene);
    }
}

// Destructor of the saved scene, called at exit.
extern "C" void ReflectionMgr__DestroySavedScene() {}

static inline void Construct(Scene* scene) { View__InitOffscreen(&scene->view); }

// Draws the scene from the camera behind the mirror into the texture of the mirror. The scene is changed for that and then
// restored.
extern "C" void ReflectionMgr__RenderEntry(Reflection* r, Scene* scene)
{
    View* view = &scene->view;
    if (!Frustum__TestSphereAndAABBIn(&scene->view.frustum, (const Sphere*)&r->instance->center, &r->instance->box, 0, 0, 0)) return;
    if (!(Dot(r->normal, scene->pos) + r->dist > 0.0f)) return;
    if (!lbl_80406028) {
        Construct(&gSavedScene);
        lbl_80406028 = 1;
        atexit(ReflectionMgr__DestroySavedScene);
    }
    Scene__Copy(&gSavedScene, scene);
    Plane__MirrorPoint((const Plane*)&r->normal.x, &scene->pos, &scene->pos);
    if (!lbl_8040602C) lbl_8040602C = 1;
    Matrix__LookAt(&scene->pos, &r->pos, &kUpVector, &gMirroredCamera);
    scene->camera = &gMirroredCamera;
    Matrix__InvertAffine(&gMirroredCamera, &scene->cameraToWorld);
    View__SetPixelSize(view, r->width, r->height);
    // The view just covers the mirror: the angles between the middles of opposite edges.
    Vec3f a, b;
    a = r->right - scene->pos;
    b = r->left - scene->pos;
    float dotX = Dot(a, b);
    float leftLength = a.Length();
    float rightLength = b.Length();
    float angleX = ACos(dotX / (leftLength * rightLength));
    a = r->top - scene->pos;
    b = r->bottom - scene->pos;
    float dotY = Dot(a, b);
    float bottomLength = a.Length();
    float topLength = b.Length();
    float angleY = ACos(dotY / (bottomLength * topLength));
    view->SetFov(angleY * kRadToDeg);
    view->SetAspect(tanf(angleX * 0.5f) / tanf(angleY * 0.5f));
    TexBind__BeginRenderTarget(r->texture, 0);
    Instance__Hide_80275DE0(r->instance);
    Scene__Render(scene, 1);
    Instance__Show_80275DD0(r->instance);
    CopyFramebuffer();
    Scene__Copy(scene, &gSavedScene);
}

// A new mirror with a new handle, not in the used list yet; 0 if there is no room.
extern "C" Reflection* ReflectionMgr__AllocEntry()
{
    Reflection* r = (Reflection*)SList__PopFront(&gReflectionMgr.free);
    if (!r) return 0;
    ReflectionMgr* mgr = &gReflectionMgr;
    r->handle.part.index = r - mgr->records;
    U16 serial = mgr->serial++;
    r->handle.part.serial = serial;
    if (r->handle.id == 0) {        // 0 stands for no mirror
        serial = mgr->serial++;
        r->handle.part.serial = serial;
    }
    r->instance = 0;
    return r;
}

#include "math/plain_calls_end.h"
