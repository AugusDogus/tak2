// The light slots of the graphics chip: ambient colour, lights of the level files, and the hardware lights of the scene.
#define OWNS_802B96B4
#include "game/functions.h"
#include "game/gfx.h"
#include "game/light.h"

// Values of the graphics library.
enum { GX_COLOR0A0 = 4 };
enum { GX_DA_MEDIUM = 2 };
struct GXLightObj { U32 words[16]; };

const int kLightSlots = 4;
// Directional lights are put this far away.
#define FAR_AWAY 1048576.0f

extern "C" { extern Vec4f lbl_803A92F0; }        // ambient colour as it was asked for

// Lighting is on, or may be switched on: its render state is not locked at 0.
static inline int LightingEnabled()
{
    if (!RenderState__Get(kRenderState_Lighting) && RenderState__IsLocked(kRenderState_Lighting)) return 0;
    return lbl_803D6BE4[0];
}

static inline Vec3f RotateInto(Vec3f& to, const Mtx44& m, const Vec3f& v)
{
    to.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
           v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
           v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return to;
}

// Called when the render states are reset.
extern "C" void fn_802BA6FC() {}

// Called when the changes of the render states start to be collected, and when they are applied.
extern "C" void fn_802BA700(int) {}
extern "C" void fn_802BA704() {}

// Sets the ambient colour. The chip gets it 1.2 times as bright, and so does the caller's vector.
extern "C" void HwLight__SetAmbient(Vec3f* color)
{
    lbl_803A92F0.x = color->x;
    lbl_803A92F0.y = color->y;
    lbl_803A92F0.z = color->z;
    lbl_803A92F0.w = 1.0f;
    color->x *= 1.2f;
    color->y *= 1.2f;
    color->z *= 1.2f;
    Color c;
    c.r = (int)(Min(color->x, 1.0f) * 255.0f);
    c.g = (int)(Min(color->y, 1.0f) * 255.0f);
    c.b = (int)(Min(color->z, 1.0f) * 255.0f);
    c.a = 255;
    GXSetChanAmbColor(GX_COLOR0A0, c);
}

// Adds a hardware light to the active ones if it is on and a slot is free. viewPos gets only the rotation of the view,
// also for a point light.
extern "C" void HwLight__AddToActive(HwLight* light)
{
    if (lbl_8040584C >= kLightSlots) return;
    if ((light->flags & kHwLight_On) && (light->flags & (kHwLight_Point | kHwLight_Directional))) {
        Vec3f unused;                    // the stack frame has room for it
        lbl_803DAA34[lbl_8040584C] = light;
        RotateInto(light->viewPos, lbl_803D5FB8, light->pos);
        lbl_8040584C++;
    }
}

// Loads a light of the level into a slot, 1.1 times as bright. `attenuation` scales the falloff of a point light;
// a directional light is scaled with the hardware lights.
extern "C" void HwLight__LoadLevelLight(int slot, Light* light, float attenuation)
{
    GXLightObj obj;
    ColorF c;
    Vec3f p;
    Color color;
    int changed;
    float scale;
    switch (light->type) {
    case kLight_Point:
        c = light->color * light->intensity;
        c = ColorF().SetScale(c, 1.1f);
        color.r = (int)(Min(c.r, 1.0f) * 255.0f);
        color.g = (int)(Min(c.g, 1.0f) * 255.0f);
        color.b = (int)(Min(c.b, 1.0f) * 255.0f);
        color.a = 255;
        GXInitLightColor(&obj, color);
        p = lbl_803D5FB8.Transform(light->pos);
        GXInitLightPos(&obj, p.x, p.y, p.z);
        GXInitLightAttn(&obj, 3.0f, 0.0f, 0.0f, light->constantAttenuation * attenuation, light->linearAttenuation * attenuation,
                        light->quadraticAttenuation * attenuation);
        break;
    case kLight_Directional:
        SceneLights__GetChanged(&changed, &scale);
        c = light->color * light->intensity * scale;
        c = ColorF().SetScale(c, 1.1f);
        color.r = (int)(Min(c.r, 1.0f) * 255.0f);
        color.g = (int)(Min(c.g, 1.0f) * 255.0f);
        color.b = (int)(Min(c.b, 1.0f) * 255.0f);
        color.a = 255;
        GXInitLightColor(&obj, color);
        RotateInto(p, lbl_803D5FB8, light->dir);
        p *= FAR_AWAY;
        GXInitLightPos(&obj, p.x, p.y, p.z);
        GXInitLightAttn(&obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    }
    lbl_80406060 |= 1 << slot;
    GXLoadLightObjImm(&obj, 1 << slot);
}

// Marks the slots from `slot` on as unused.
extern "C" void HwLight__DisableFrom(int slot)
{
    for (; slot < kLightSlots; slot++) lbl_80406060 &= ~(1 << slot);
}

extern "C" void HwLight__RemoveFromActive(HwLight* light)
{
    int kept = 0;
    for (int i = 0; i < lbl_8040584C; i++) {
        HwLight* l = lbl_803DAA34[i];
        if (l != light) {
            if (i != kept) lbl_803DAA34[kept] = l;
            kept++;
        }
    }
    if (kept != lbl_8040584C) lbl_8040584C = kept;
}

// Loads the active hardware lights into their slots if they or the scale of their colours changed.
extern "C" void HwLight__LoadActive()
{
    if (!LightingEnabled()) return;
    if (!lbl_8040584C) return;
    int changed;
    float scale;
    SceneLights__GetChanged(&changed, &scale);
    if (!changed && !lbl_80405850) return;
    lbl_80406060 = 0;
    for (int i = 0; i < lbl_8040584C; i++) {
        HwLight* light = lbl_803DAA34[i];
        if ((light->flags & (kHwLight_Point | kHwLight_Directional)) && (light->flags & kHwLight_On)) {
            lbl_80406060 |= 1 << i;
            GXLightObj obj;
            Color color;
            Vec3f v;
            color.r = (int)(Clamp(light->color.x * scale, 0.0f, 1.0f) * 255.0f);
            color.g = (int)(Clamp(light->color.y * scale, 0.0f, 1.0f) * 255.0f);
            color.b = (int)(Clamp(light->color.z * scale, 0.0f, 1.0f) * 255.0f);
            color.a = 255;
            GXInitLightColor(&obj, color);
            switch (light->flags & (kHwLight_Point | kHwLight_Directional)) {
            case kHwLight_Directional: {
                const Vec3f& dir = light->viewPos;
                v.Set(dir.x, dir.y, dir.z);
                float len = v.Length();
                v *= 1.0f / len;
                v *= FAR_AWAY;
                GXInitLightPos(&obj, v.x, v.y, v.z);
                GXInitLightAttn(&obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                break;
            }
            case kHwLight_Point: {
                const Vec3f& pos = light->viewPos;
                GXInitLightPos(&obj, pos.x, pos.y, pos.z);
                GXInitLightAttn(&obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                GXInitLightDistAttn(&obj, light->falloff, 0.01f, GX_DA_MEDIUM);
                break;
            }
            }
            GXLoadLightObjImm(&obj, 1 << i);
        }
    }
    SceneLights__ClearChanged();
    lbl_80405850 = 0;
}

// Updates viewPos of the active lights after a change of the view. Returns nothing.
extern "C" int HwLight__UpdateViewPositions()
{
    for (int i = 0; i < lbl_8040584C; i++) {
        HwLight* light = lbl_803DAA34[i];
        RotateInto(light->viewPos, lbl_803D5FB8, light->pos);
    }
    lbl_80405850 = 1;
}
