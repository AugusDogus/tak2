// The lights of a level (LightMgr): search by name, and the update that moves and flickers them every frame.
#define OWNS_80278A80
#include "game/functions.h"
#include "game/actor.h"
#include "game/light.h"
#include "game/model.h"
#include "game/script.h"

extern "C" {
extern F32 lbl_80405804;                // seconds of real time in which the lights were updated
extern S32 lbl_80405F88;                // random seed

void LightMgr__UpdatePointLight(LightMgr* mgr, Light* light);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

static inline float A(const ColorF& c) { return c.a; }
static inline ColorF& SetProduct(ColorF& c, const ColorF& p, const ColorF& o)
{
    c.Set(p.R() * o.R(), p.G() * o.G(), p.B() * o.B(), A(p) * A(o));
    return c;
}
static inline ColorF operator*(const ColorF& p, const ColorF& o)
{
    ColorF c;
    return SetProduct(c, p, o);
}

extern "C" {

// The light of the level with this name, 0 if there is none.
Light* LightMgr__FindByName(LightMgr* mgr, const char* name)
{
    for (unsigned i = 0; i < mgr->count; i++) {
        Light* light = mgr->lights[i];
        if (light && name) {
            if (!strcmp(light->name, name)) return light;
        }
    }
    return 0;
}

// Update of a frame: moves the point lights and hands the ambient light and the strongest directional light to the
// hardware lights. The dynamic lights are moved twice.
void LightMgr__Update(LightMgr* mgr)
{
    if (!mgr->IsActive()) return;
    SceneLights__RemoveAllLights();
    lbl_80405804 += (float)gTime.delta * 0.001f;
    Light* brightest = 0;
    float most = 0.0f;
    unsigned i;
    for (i = 0; i < mgr->count; i++) {
        Light* light = mgr->lights[i];
        if (light->type == kLight_Point) LightMgr__UpdatePointLight(mgr, light);
        if (light->type == kLight_Directional) {
            float brightness = (light->color * light->color).Ref().Sum();
            if (brightness > most) {
                most = brightness;
                brightest = light;
            }
        }
        if (light->type == kLight_Ambient) SceneLights__SetAmbientColor(light);
    }
    for (i = 0; i < mgr->dynamicCount; i++) {
        if (mgr->Dynamic(i)->type == kLight_Point) LightMgr__UpdatePointLight(mgr, mgr->Dynamic(i));
    }
    if (brightest) {
        Vec3f rgb;
        rgb.Set(brightest->color.r, brightest->color.g, brightest->color.b);
        Vec3f pos = brightest->pos;
        Vec3f color = rgb;
        SceneLights__SetDirectionalLight(&pos, &color);
    }
    for (i = 0; i < mgr->dynamicCount; i++) {
        if (mgr->Dynamic(i)->type == kLight_Point) LightMgr__UpdatePointLight(mgr, mgr->Dynamic(i));
    }
}

// Animates a point light while the game is not paused: random intensity, the place on the actor or bone it is attached
// to, and random movement around its base.
void LightMgr__UpdatePointLight(LightMgr*, Light* light)
{
    if (gTime.mode && (light->flags & kLight_On)) {
        light->intensity = RANDOM(1.0f - light->intensityNoise, 1.0f);
        if (light->IsAttached()) {
            if (light->bone) {
                Mtx44 world;
                world.Mul(light->bone->world, light->actor->ts->mtx);
                light->SetPos(light->local * world + light->Offset());
            } else {
                light->pos = light->Local() * light->actor->rot + light->actor->pos + light->Offset();
            }
        }
        if (light->flags & kLight_Jitter) {
            Vec3f move(RANDOM(-1.0f, 1.0f), RANDOM(-1.0f, 1.0f), RANDOM(-1.0f, 1.0f));
            move *= light->jitter;
            light->pos = light->base + move;
        } else if (light->flags & kLight_JitterCm) {
            Vec3f move(RANDOM(-1.0f, 1.0f), RANDOM(-1.0f, 1.0f), RANDOM(-1.0f, 1.0f));
            move *= light->jitterCm * 0.5f;
            light->pos = light->Base() + move;
        }
    }
}

// Switches off the hardware lights from this slot on, if the level has lights at all.
void LightMgr__DisableHwLightsFrom(LightMgr* mgr, int slot)
{
    if (lbl_803D617C.count + lbl_803D617C.dynamicCount) HwLight__DisableFrom((void*)slot);
}

}
