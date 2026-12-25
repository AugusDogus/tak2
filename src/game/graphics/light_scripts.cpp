// Script natives of the lights: making and removing point lights, their settings, and lights that follow an actor.
#define OWNS_800971C4
#include "game/functions.h"
#include "game/actor.h"
#include "game/light.h"
#include "game/script.h"

static inline Light* PopLight(ts_Actor* ts, int thread) { return (Light*)ts_PopInt(ts, thread); }
static inline void PopVector(ts_Actor* ts, int thread, Vec3f& v) {
    v.x = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.z = ts_PopFloat(ts, thread);
}
static inline void Assign(Vec3f& to, const Vec3f& v) { to = v; }

extern "C" {
// Arguments: position, red, green, blue, quadratic attenuation. Pushes the new light.
void Light__CreatePointLight(ts_Actor* ts, int thread) {
    Vec3f pos;
    PopVector(ts, thread, pos);
    float red = ts_PopFloat(ts, thread);
    float green = ts_PopFloat(ts, thread);
    float blue = ts_PopFloat(ts, thread);
    float attenuation = ts_PopFloat(ts, thread);
    Light* light = PORT_NEW(Light);
    memset(light, 0, sizeof(Light));
    light->type = kLight_Point;
    ColorF color(red, green, blue, 1.0f);
    light->color = color;
    light->SetPos(pos);
    light->SetAttenuation(0.0f, 0.0f, attenuation);
    LightMgr__AddDynamicLight((char*)&lbl_803D617C, light);
    ts_PushInt(ts, thread, (int)light);
}

void Light__DestroyPointLight(ts_Actor* ts, int thread) {
    Light* light = PopLight(ts, thread);
    LightMgr__RemoveDynamicLight((char*)&lbl_803D617C, (char*)light);
    if (light) delete light;
}

// Arguments: position, light.
void Light__SetPointLightPos(ts_Actor* ts, int thread) {
    Vec3f pos;
    PopVector(ts, thread, pos);
    PopLight(ts, thread)->pos = pos;
}

// Arguments: red, green, blue, light.
void Light__SetPointLightColor(ts_Actor* ts, int thread) {
    float red = ts_PopFloat(ts, thread);
    float green = ts_PopFloat(ts, thread);
    float blue = ts_PopFloat(ts, thread);
    Light* light = PopLight(ts, thread);
    ColorF color(red, green, blue, 1.0f);
    light->color = color;
}

// Arguments: quadratic attenuation, light.
void Light__SetPointLightAttenuation(ts_Actor* ts, int thread) {
    float attenuation = ts_PopFloat(ts, thread);
    PopLight(ts, thread)->quadraticAttenuation = attenuation;
}

// Arguments: 1 for on or 0 for off, light.
void Light__Enable(ts_Actor* ts, int thread) {
    int on = 1;
    if (!ts_PopInt(ts, thread)) on = 0;
    Light* light = PopLight(ts, thread);
    if (on) light->flags |= kLight_On;
    else light->flags &= ~kLight_On;
}

// Arguments: name of the light, 1 for on or 0 for off. The name is not freed when there is no such light.
void Light__EnableByName(ts_Actor* ts, int thread) {
    int on = 1;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (!ts_PopInt(ts, thread)) on = 0;
    Light* light = (Light*)LightMgr__FindByName((char*)&lbl_803D617C, name);
    if (!light) return;
    if (on) light->flags |= kLight_On;
    else light->flags &= ~kLight_On;
    if (owned && name) delete[] name;
}

void Light__GetPointLightAttenuation(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, PopLight(ts, thread)->quadraticAttenuation);
}

// Pushes red, green, blue and alpha, in this order.
void Light__GetPointLightColorRGBA(ts_Actor* ts, int thread) {
    ColorF copy;
    ColorF& color = copy;               // the reference is needed for the same code
    color = PopLight(ts, thread)->color;
    ts_PushFloat(ts, thread, color.r);
    ts_PushFloat(ts, thread, color.g);
    ts_PushFloat(ts, thread, color.b);
    ts_PushFloat(ts, thread, color.a);
}

void Light__SetIntensity(ts_Actor* ts, int thread) {
    Light* light = PopLight(ts, thread);
    light->intensity = ts_PopFloat(ts, thread);
}

void Light__SetIntensityNoise(ts_Actor* ts, int thread) {
    Light* light = PopLight(ts, thread);
    light->intensityNoise = ts_PopFloat(ts, thread);
}

// The same as Light__SetPointLightAttenuation, with the light as the first argument.
void Light__SetQuadraticAttenuation(ts_Actor* ts, int thread) {
    Light* light = PopLight(ts, thread);
    light->quadraticAttenuation = ts_PopFloat(ts, thread);
}

// Arguments: light, actor, name of a bone or "" for none, place relative to the actor or bone.
void Light__AttachToActor(ts_Actor* ts, int thread) {
    Light* light = PopLight(ts, thread);
    Vec3f local;
    CActor* actor = (CActor*)ts_PopInt(ts, thread);
    int owned;
    char* boneName = ts_PopString(ts, thread, &owned);
    PopVector(ts, thread, local);
    Bone* bone = 0;
    if (boneName != 0 && boneName[0] != 0) Skeleton__FindBoneByName(actor->ts->skeleton, &bone, boneName);
    light->bone = bone;
    Assign(light->local, local);
    Assign(light->offset, Vec3f(0.0f, 0.0f, 0.0f));
    light->actor = actor;
    if (owned && boneName) delete[] boneName;
}
}
