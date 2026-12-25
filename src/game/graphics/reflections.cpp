// Mirrors: the instances that show a reflection, and the drawing of the mirrored view into their textures.
#define OWNS_80294C84
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/camera.h"
#include "game/gfx.h"

extern "C" {
extern F32 lbl_80406F8C;                    // 180 / pi
extern Vec3f lbl_803D6148;                  // up
extern S32 lbl_80406028, lbl_8040602C;      // guards of the next two
extern Scene lbl_803D57AC;                  // copy of the scene that is drawn
extern Mtx44 lbl_803D5B54;                  // the mirrored camera
void CopyFramebuffer() asm("TexBind__CopyFramebuffer");      // to the texture given to fn_802C0368
void ReflectionMgr__FreeEntry(unsigned handle);
void ReflectionMgr__FreeAll();
void fn_80298A5C();
void fn_80298A60(Reflection* r, Scene* scene);
Reflection* ReflectionMgr__AllocEntry();
}

// Sets up the manager with room for `count` mirrors.
extern "C" void fn_80298354(int count)
{
    memset(&lbl_803D6F58, 0, sizeof(ReflectionMgr));
    lbl_803D6F58.count = count;
    lbl_803D6F58.records = (Reflection*)MemAlloc(count * sizeof(Reflection), 8);
    fn_801BBAB8(&lbl_803D6F58.free, 0);
    SList__LinkArray(&lbl_803D6F58.free, lbl_803D6F58.records, lbl_803D6F58.count, sizeof(Reflection));
    fn_801BBAB8(&lbl_803D6F58.used, 0);
    for (Reflection* r = lbl_803D6F58.free.head; r; r = r->next) r->handle.id = 0;
    lbl_803D6F58.enabled = 1;
}

extern "C" void ReflectionMgr__Reset()
{
    ReflectionMgr__FreeAll();
    for (Reflection* r = lbl_803D6F58.free.head; r; r = r->next) r->handle.id = 0;
    lbl_803D6F58.enabled = 1;
}

// Frees everything the manager has.
extern "C" void fn_80298450()
{
    ReflectionMgr__FreeAll();
    ReflectionMgr* mgr = &lbl_803D6F58;
    if (mgr->records) MemFree(mgr->records);
    memset(mgr, 0, sizeof(ReflectionMgr));
}

// Makes an instance a mirror that shows its reflection in `texture`. The mirror is the xy plane of the instance, the middles
// of its edges come from the box of the model (`left` and `bottom` are at the upper ends of x and y). Returns the handle, 0 if
// there is no room.
extern "C" int fn_802984A0(Instance* inst, int texture)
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
    r->left = inst->model->center;
    r->left.x = inst->model->box.hi.x;
    r->right = inst->model->center;
    r->right.x = inst->model->box.lo.x;
    r->bottom = inst->model->center;
    SetY(r->bottom, inst->model->box.hi.y);
    r->top = inst->model->center;
    SetY(r->top, inst->model->box.lo.y);
    r->left = inst->mtx.Transform(r->left);
    r->right = inst->mtx.Transform(r->right);
    r->bottom = inst->mtx.Transform(r->bottom);
    r->top = inst->mtx.Transform(r->top);
    r->width = TexBind__GetWidth(texture);
    r->height = TexBind__GetHeight(texture);
    SList__PushFront(&lbl_803D6F58.used, r);
    return r->handle.id;
}

extern "C" void ReflectionMgr__FreeEntry(unsigned handle)
{
    ReflectionMgr* mgr = &lbl_803D6F58;
    Reflection* r = &mgr->records[handle >> 16];
    if (r->handle.id == handle) {
        r->handle.id = 0;
        SList__Remove(&mgr->used, r);
        SList__PushFront(&mgr->free, r);
    }
}

extern "C" void ReflectionMgr__FreeAll()
{
    while (lbl_803D6F58.used.head) ReflectionMgr__FreeEntry(lbl_803D6F58.used.head->handle.id);
}

// Draws all mirrors that the scene shows.
extern "C" void ReflectionMgr__RenderAll(Scene* scene)
{
    ReflectionMgr* mgr = &lbl_803D6F58;
    if (mgr->enabled && mgr->used.head) {
        fn_80270A7C(&scene->view.frustum, &scene->cameraToWorld);
        for (Reflection* r = mgr->used.head; r; r = r->next) fn_80298A60(r, scene);
    }
}

// Destructor of the saved scene, called at exit.
extern "C" void fn_80298A5C() {}

static inline void Construct(Scene* scene) { View__InitOffscreen(&scene->view); }

// Draws the scene from the camera behind the mirror into the texture of the mirror. The scene is changed for that and then
// restored.
extern "C" void fn_80298A60(Reflection* r, Scene* scene)
{
    View* view = &scene->view;
    if (!Frustum__TestSphereAndAABBIn((char*)&scene->view.frustum, (char*)&r->instance->center, (char*)&r->instance->box, 0, 0, 0)) return;
    if (!(Dot(r->normal, scene->pos) + r->dist > 0.0f)) return;
    if (!lbl_80406028) {
        Construct(&lbl_803D57AC);
        lbl_80406028 = 1;
        atexit(fn_80298A5C);
    }
    fn_802B139C(&lbl_803D57AC, scene);
    fn_801C98DC(&r->normal.x, &scene->pos, &scene->pos);
    if (!lbl_8040602C) lbl_8040602C = 1;
    fn_8020C6D4(&scene->pos, &r->pos, &lbl_803D6148, (char*)&lbl_803D5B54);
    scene->camera = &lbl_803D5B54;
    fn_8020E6CC(&lbl_803D5B54, &scene->cameraToWorld);
    fn_802B7088(view, r->width, r->height);
    // The view just covers the mirror: the angles between the middles of opposite edges.
    Vec3f a, b;
    a = r->left - scene->pos;
    b = r->right - scene->pos;
    float dotX = Dot(a, b);
    float leftLength = a.Length();
    float rightLength = b.Length();
    float angleX = ACos(dotX / (leftLength * rightLength));
    a = r->bottom - scene->pos;
    b = r->top - scene->pos;
    float dotY = Dot(a, b);
    float bottomLength = a.Length();
    float topLength = b.Length();
    float angleY = ACos(dotY / (bottomLength * topLength));
    view->SetFov(angleY * lbl_80406F8C);
    view->SetAspect(tanf(angleX * 0.5f) / tanf(angleY * 0.5f));
    fn_802C0368(r->texture, 0);
    fn_80275DE0(r->instance);
    fn_8029C0F8(scene, 1);
    fn_80275DD0(r->instance);
    CopyFramebuffer();
    fn_802B139C(scene, &lbl_803D57AC);
}

// A new mirror with a new handle, not in the used list yet; 0 if there is no room.
extern "C" Reflection* ReflectionMgr__AllocEntry()
{
    Reflection* r = (Reflection*)fn_801BBBB8(&lbl_803D6F58.free);
    if (!r) return 0;
    ReflectionMgr* mgr = &lbl_803D6F58;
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
