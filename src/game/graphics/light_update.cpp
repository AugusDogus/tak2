// The lights of a level (LightMgr): search by name, and the update that moves and flickers them every frame.
#include "game/functions.h"
#include "game/actor.h"
#include "game/light.h"
#include "game/model.h"
#include "game/script.h"

extern "C" {
static F32 updateTime = 0.0f;                // seconds of real time in which the lights were updated
}

#define RANDOM(lo, hi) RandRange(&gRandom.seed, lo, hi)

extern "C" {
// The light of the level with this name, 0 if there is none.
Light* LightMgr__FindByName(LightMgr* self, const char* name)
{
    for (unsigned i = 0; i < self->count; i++) {
        Light* light = self->lights[i];
        if (light && name) {
            if (!strcmp(light->name, name)) return light;
        }
    }
    return 0;
}

// Update of a frame: moves the point lights and sets the ambient colour of the scene, and lets the strongest directional light cast the shadows, from
// its place, not its direction. The dynamic lights are moved twice.
void LightMgr__Update(LightMgr* self)
{
    if (!self->IsActive()) return;
    SceneLights__RemoveAllLights();
    Light* brightest = 0;
    float most = 0.0f;
    updateTime += (float)gTime.delta * 0.001f;
    unsigned i;
    for (i = 0; i < self->count; i++) {
        Light* light = self->lights[i];
        if (light->type == kLight_Point) LightMgr__UpdatePointLight(self, light);
        if (light->type == kLight_Directional) {
            float brightness = (light->color * light->color).Ref().Sum();
            if (brightness > most) {
                most = brightness;
                brightest = light;
            }
        }
        if (light->type == kLight_Ambient) SceneLights__SetAmbientColor((Vec3f*)&light->color);
    }
    for (i = 0; i < self->dynamicCount; i++) {
        if (self->Dynamic(i)->type == kLight_Point) LightMgr__UpdatePointLight(self, self->Dynamic(i));
    }
    if (brightest) {
        Vec3f rgb;
        rgb.Set(brightest->color.r, brightest->color.g, brightest->color.b);
        Vec3f pos = brightest->pos;
        Vec3f color = rgb;
        SceneLights__SetFixedShadowLight(&pos, &color);
    }
    for (i = 0; i < self->dynamicCount; i++) {
        if (self->Dynamic(i)->type == kLight_Point) LightMgr__UpdatePointLight(self, self->Dynamic(i));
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
        } else if (light->flags & kLight_JitterWidth) {
            Vec3f move(RANDOM(-1.0f, 1.0f), RANDOM(-1.0f, 1.0f), RANDOM(-1.0f, 1.0f));
            move *= light->jitterWidth * 0.5f;
            light->pos = light->Base() + move;
        }
    }
}

// Dropped by the linker of the original, which kept its constants. The code is a guess.
void LightMgr__Dropped3(LightMgr*, Light* light) { light->intensity = 0.0f; }

// Switches off the hardware lights from this slot on, if the level has lights at all.
void LightMgr__DisableHwLightsFrom(LightMgr* self, int slot)
{
    if (gLightMgr.count + gLightMgr.dynamicCount) HwLight__DisableFrom(slot);
}

}
