// The hardware lights of the scene: a pool of lights, the ambient colour, the light that casts shadows and projected lights.
#define OWNS_80287AF8
#include "game/functions.h"
#include "math/geom.h"
#include "game/camera.h"
#include "game/light.h"
#include "game/offset.h"
#include "game/particle.h"

struct PooledFrustum {
    PooledFrustum* next;
    Frustum frustum;                // 0x04
};

extern "C" {
extern Vec3f lbl_803D60DC[8];       // corners of the projected light that is drawn
extern Color lbl_8040581C;          // blue

int fn_8028B01C(int id);
void fn_8028ACC8(float scale);
void fn_8028B0A0();
SceneLight* fn_8028B264();
void SceneLights__RebuildCache();
void SceneLights__ClampColor(Vec3f* color);
void fn_8028B568(SceneLight* light, Scene* scene);
void SceneLights__RefreshProjectedFlag();
}

// Makes a pool for `count` lights.
extern "C" void SceneLights__Initialize(int count)
{
    memset(&lbl_803D6224, 0, sizeof(SceneLights));
    lbl_803D6224.count = count;
    lbl_803D6224.records = (SceneLight*)MemAlloc(count * sizeof(SceneLight), 8);
    fn_801BBAB8(&lbl_803D6224.free, 0);
    SList__LinkArray(&lbl_803D6224.free, lbl_803D6224.records, lbl_803D6224.count, sizeof(SceneLight));
    fn_801BBAB8(&lbl_803D6224.used, 0);
    fn_801BBAB8(&lbl_803D6224.suspended, 0);
    for (SceneLight* light = lbl_803D6224.free.head; light; light = light->next) light->handle.id = 0;
    SceneLights* lights = &lbl_803D6224;
    float ambient = 0.2f;
    lights->changed = 0;
    lights->scale = 1.0f;
    lights->ambient.x = ambient;
    lights->ambient.y = ambient;
    lights->ambient.z = ambient;
}

// Removes all lights and sets the ambient colour of the hardware to its default.
extern "C" void fn_8028AAE8()
{
    F32 grey[3] = { 0.2f, 0.2f, 0.2f };
    Vec3f color = *(Vec3f*)grey;
    fn_802BA708(&color);
    fn_8028B0A0();
}

// Frees the pool.
extern "C" void fn_8028AB48()
{
    SceneLights* lights = &lbl_803D6224;
    if (lights->records) {
        fn_8028AAE8();
        MemFree(lights->records);
        memset(lights, 0, sizeof(SceneLights));
    }
}

extern "C" void SceneLights__SetAmbientColor(const Vec3f* color)
{
    lbl_803D6224.ambient = *color;
    SceneLights__ClampColor(&lbl_803D6224.ambient);
    Vec3f c = lbl_803D6224.ambient;     // fn_802BA708 changes its argument
    fn_802BA708(&c);
}

// The ambient colour.
extern "C" Vec3f* fn_8028AC10() { return &lbl_803D6224.ambient; }

// Sets the ambient colour of the hardware and the scale for one object; fn_8028AC74 sets them back.
extern "C" void SceneLights__ApplyAmbient(Vec3f color, float scale)
{
    Vec3f c = color;
    fn_802BA708(&c);
    fn_8028ACC8(scale);
}

// Sets the ambient colour of the hardware and the scale back to those of the scene.
extern "C" void fn_8028AC74()
{
    Vec3f c = lbl_803D6224.ambient;
    fn_802BA708(&c);
    fn_8028ACC8(1.0f);
}

// Sets the scale of all light colours.
extern "C" void fn_8028ACC8(float scale)
{
    SceneLights* lights = &lbl_803D6224;
    if (scale == lights->scale) return;
    lights->scale = scale;
    lights->changed = 1;
}

// Reads whether colours have changed, and the scale. Either pointer may be 0.
extern "C" void fn_8028ACEC(S32* changed, F32* scale)
{
    if (changed) *changed = lbl_803D6224.changed;
    if (scale) *scale = lbl_803D6224.scale;
}

extern "C" void fn_8028AD18() { lbl_803D6224.changed = 0; }

// Adds a copy of `desc` to the lights. Returns its handle, or 0 if the pool is empty.
extern "C" int fn_8028AD28(const HwLight* desc)
{
    SceneLight* light = fn_8028B264();
    if (!light) return 0;
    SList__PushFront(&lbl_803D6224.used, light);
    light->light = *desc;
    if (light->light.flags & kHwLight_Directional) NormFast(light->light.pos);
    fn_802BA81C(&light->light);
    SceneLights__RebuildCache();
    return light->handle.id;
}

// Sets the position of a light, or the direction of a directional one. Returns 0 if the light is gone.
extern "C" int fn_8028AE7C(unsigned handle, const Vec3f* pos)
{
    SceneLight* light = &lbl_803D6224.records[handle >> 16];
    if (light->handle.id != handle) return 0;
    light->light.pos = *pos;
    if (light->light.flags & kHwLight_Directional) NormFast(light->light.pos);
    return 1;
}

// Sets the colour of a light. Returns 0 if the light is gone.
extern "C" int fn_8028AF88(unsigned handle, Vec3f* color)
{
    SceneLights* lights = &lbl_803D6224;
    SceneLight* light = &lights->records[handle >> 16];
    if (light->handle.id != handle) return 0;
    if (memcmp(&light->light.color, color, sizeof(Vec3f))) {
        light->light.color = *color;
        lights->changed = 1;
    }
    return 1;
}

// Removes a light. Returns 0 if it is gone already.
extern "C" int fn_8028B01C(int id)
{
    unsigned handle = id;
    SceneLights* lights = &lbl_803D6224;
    SceneLight* light = &lights->records[handle >> 16];
    if (light->handle.id != handle) return 0;
    light->handle.id = 0;
    HwLight__RemoveFromActive(&light->light);
    SList__Remove(&lights->used, light);
    SList__PushFront(&lights->free, light);
    SceneLights__RebuildCache();
    SceneLights__RefreshProjectedFlag();
    return 1;
}

// Removes all lights.
extern "C" void fn_8028B0A0()
{
    while (lbl_803D6224.used.head) fn_8028B01C(lbl_803D6224.used.head->handle.id);
}

// Remembers the ambient colour for fn_8028B11C.
extern "C" void fn_8028B0F4() { OFF(Vec3f, &lbl_803D6224, 0x3C) = lbl_803D6224.ambient; }

// Brings the remembered ambient colour back.
extern "C" void fn_8028B11C() { SceneLights__SetAmbientColor(&OFF(Vec3f, &lbl_803D6224, 0x3C)); }

// Switches the directional lights off; fn_8028B1C4 brings them back.
extern "C" void fn_8028B144()
{
    SceneLight* next = lbl_803D6224.used.head;
    while (next) {
        SceneLight* light = next;
        next = next->next;
        if (light->light.flags & kHwLight_Directional) {
            HwLight__RemoveFromActive(&light->light);
            SList__Remove(&lbl_803D6224.used, light);
            SList__PushFront(&lbl_803D6224.suspended, light);
        }
    }
    SceneLights__RebuildCache();
    SceneLights__RefreshProjectedFlag();
}

// Removes the directional lights and brings back those that fn_8028B144 has switched off.
extern "C" void fn_8028B1C4()
{
    SceneLight* next = lbl_803D6224.used.head;
    while (next) {
        SceneLight* light = next;
        next = next->next;
        if (light->light.flags & kHwLight_Directional) fn_8028B01C(light->handle.id);
    }
    while (lbl_803D6224.suspended.head) {
        SceneLight* light = lbl_803D6224.suspended.head;
        SList__Remove(&lbl_803D6224.suspended, light);
        SList__PushFront(&lbl_803D6224.used, light);
        fn_802BA81C(&light->light);
    }
    SceneLights__RebuildCache();
}

// Takes a record from the pool and gives it a handle, which is never 0. Returns 0 if all are in use.
extern "C" SceneLight* fn_8028B264()
{
    SceneLight* light = (SceneLight*)fn_801BBBB8(&lbl_803D6224.free);
    if (!light) return 0;
    SceneLights* lights = &lbl_803D6224;
    light->handle.part.index = light - lights->records;
    U16 serial = lights->serial++;
    light->handle.part.serial = serial;
    if (light->handle.id == 0) {
        serial = lights->serial++;
        light->handle.part.serial = serial;
    }
    return light;
}

// Chooses the light that casts the shadows: the brightest directional light that is on and has a positive y.
extern "C" void SceneLights__RebuildCache()
{
    if (lbl_803D6224.useFixedShadowLight) return;
    SceneLight* light = lbl_803D6224.used.head;
    HwLight* old = lbl_803D6224.shadowLight;
    lbl_803D6224.shadowLight = 0;
    float best = 0.0f;
    for (; light; light = light->next) {
        if ((light->light.flags & (kHwLight_On | kHwLight_Directional)) != (kHwLight_On | kHwLight_Directional)) continue;
        float brightness = LenSq(light->light.color);
        if (brightness <= best) continue;
        if (light->light.pos.y <= 0.0f) continue;
        best = brightness;
        lbl_803D6224.shadowLight = &light->light;
    }
    if (old == lbl_803D6224.shadowLight) return;
    if (old) ShadowMgr__RemoveLightFromAll(old);
    if (lbl_803D6224.shadowLight) ShadowMgr__AddLightToAll(lbl_803D6224.shadowLight);
}

// The light that casts the shadows.
extern "C" HwLight* fn_8028B3F8() { return lbl_803D6224.shadowLight; }

// Lets a light with this direction and colour cast the shadows from now on, not one of the scene.
extern "C" void SceneLights__SetDirectionalLight(const Vec3f* dir, const Vec3f* color)
{
    lbl_803D6224.fixedShadowLight.pos = *dir;
    SceneLights* lights = &lbl_803D6224;
    HwLight* old = lights->shadowLight;
    lights->fixedShadowLight.color.x = color->x;
    lights->fixedShadowLight.color.y = color->y;
    lights->fixedShadowLight.color.z = color->z;
    lights->fixedShadowLight.flags = kHwLight_On | kHwLight_Directional;
    lights->useFixedShadowLight = 1;
    lights->shadowLight = &lights->fixedShadowLight;
    if (old == lights->shadowLight) return;
    if (old) ShadowMgr__RemoveLightFromAll(old);
    if (lights->shadowLight) ShadowMgr__AddLightToAll(lights->shadowLight);
}

extern "C" void SceneLights__ClampColor(Vec3f* color)
{
    if (color->x > 1.0f) color->x = 1.0f;
    if (color->y > 1.0f) color->y = 1.0f;
    if (color->z > 1.0f) color->z = 1.0f;
}

extern "C" void SceneLights__RenderProjectedLights(Scene* scene)
{
    if (!lbl_803D6224.hasProjected) return;
    for (SceneLight* light = lbl_803D6224.used.head; light; light = light->next) {
        unsigned flags = light->light.flags;
        if (flags & kHwLight_On) {
            switch (flags & kHwLight_Projected) {
            case 0:
                break;
            case kHwLight_Projected:
                fn_8028B568(light, scene);
                break;
            }
        }
    }
}

// Draws the scene with the texture of a projected light on it, and the edges of the light's view volume.
extern "C" void fn_8028B568(SceneLight* light, Scene* scene)
{
    fn_802992B4(0);
    ProjectedTexture__BeginPass(2);
    TextureStageState__SetupStage(0, 1, light->texture, 2, 0, 0, 1);
    fn_802B2524(0, 0);
    fn_802B2524(0, 1);
    fn_802B2524(0, 2);
    fn_802B2524(0, 3);
    fn_802B2524(0, 4);
    fn_802B2524(0, 5);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Push();
    MatrixStack__MultMatrix(&light->projection->mtx);
    MatrixStack__MultMatrix(&light->view->mtx);
    for (int i = 0; i < 8; i++) lbl_803D60DC[i] = light->world->mtx.Transform(light->frustum->frustum.corners[i]);
    // near side
    DebugDraw__QueueLine(&lbl_803D60DC[0], &lbl_803D60DC[1], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[1], &lbl_803D60DC[2], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[2], &lbl_803D60DC[3], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[3], &lbl_803D60DC[0], &lbl_8040581C);
    // far side
    DebugDraw__QueueLine(&lbl_803D60DC[4], &lbl_803D60DC[5], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[5], &lbl_803D60DC[6], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[6], &lbl_803D60DC[7], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[7], &lbl_803D60DC[4], &lbl_8040581C);
    // from near to far
    DebugDraw__QueueLine(&lbl_803D60DC[0], &lbl_803D60DC[4], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[1], &lbl_803D60DC[5], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[2], &lbl_803D60DC[6], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[3], &lbl_803D60DC[7], &lbl_8040581C);
    SceneMgr__RenderAllBucketsCulled((int)scene, 0, 0);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Pop();
    fn_802B256C();
    fn_8029939C();
    fn_80299504();
}

// Looks whether any projected light is on.
extern "C" void SceneLights__RefreshProjectedFlag()
{
    SceneLights* lights = &lbl_803D6224;
    SceneLight* light = lights->used.head;
    lights->hasProjected = 0;
    for (; light; light = light->next) {
        if ((light->light.flags & (kHwLight_On | kHwLight_Projected)) == (kHwLight_On | kHwLight_Projected)) {
            lights->hasProjected = 1;
            return;
        }
    }
}
