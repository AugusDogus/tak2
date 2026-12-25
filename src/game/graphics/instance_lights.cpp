// The lights that shine on an instance (LightSet), and the lights of the level (LightMgr).
#define OWNS_802756BC
#include "game/functions.h"
#include "game/files.h"
#include "game/light.h"
#include "game/offset.h"
#include "math/geom.h"

enum { kMaxAmbientLights = 2, kMaxLights = 3 };

// game/light.h calls this flag kLightSet_Unlit, but it says that LightSet__Fill has filled the set.
enum { kLightSet_Filled = 8 };

// Bits of Instance::lightMask
enum {
    kLightMask_Ambient = 2,
    kLightMask_Directional = 4,
    kLightMask_Point = 8
};

extern "C" {
extern Vec3f lbl_803D61B8;          // the place that is lit
extern U32 lbl_80406074;            // light mask of the instance
extern S32 lbl_804057F8;            // point lights are on
extern Vec3f lbl_803A8D18;          // ambient colour without ambient lights: black
extern F32 lbl_804057FC;            // a light that is attenuated more than this is left out
extern S32 lbl_80405800;            // draw lines to the lights in use

void LightSet__Fill(LightSet* set, U32 mask);
void LightSet__InsertLight(LightSet* set, int max, Light* light);
void LightMgr__Clear(LightMgr* mgr);
}

// Entry i of a list of a LightSet. Array elements would give other code.
#define AMBIENT_LIGHT(set, i) OFF(Light*, set, (i) * 8 + 0x08)
#define AMBIENT_DIST(set, i) OFF(F32, set, (i) * 8 + 0x0C)
#define POINT_LIGHT(set, i) OFF(Light*, set, (i) * 8 + 0x1C)
#define POINT_DIST(set, i) OFF(F32, set, (i) * 8 + 0x20)
#define DIRECTIONAL_LIGHT(set, i) OFF(Light*, set, (i) * 8 + 0x38)
#define DIRECTIONAL_DIST(set, i) OFF(F32, set, (i) * 8 + 0x3C)
// Appends to the list at offset `list` of the set, with distance 0.
#define APPEND_LIGHT(set, count, list, light) \
    do { \
        int entry = set->count * 8; \
        OFF(Light*, (char*)set + entry, list) = light; \
        U32 n = set->count; \
        entry = n * 8; \
        OFF(F32, (char*)set + entry, list + 4) = 0.0f; \
        set->count = n + 1; \
    } while (0)

extern "C" {

// Constructor of LightSet.
LightSet* LightSet__Construct(LightSet* self)
{
    memset(self, 0, sizeof(LightSet));
    return self;
}

// Destructor of LightSet.
void LightSet__Destroy(LightSet* self, int flags)
{
    if (flags & 1) delete self;
}

// Fills a set. For each type it takes all lights of the level if there are few enough of them; the set then keeps them.
// A type that the mask leaves out counts as chosen.
void LightSet__Fill(LightSet* set, U32 mask)
{
    set->flags = 0;
    set->ambientCount = 0;
    set->pointCount = 0;
    set->directionalCount = 0;
    if (!lbl_803D617C.IsActive()) return;
    unsigned i;
    set->flags |= kLightSet_Filled;
    if (mask & kLightMask_Ambient) {
        if (lbl_803D617C.ambientCount <= kMaxAmbientLights) {
            for (i = 0; i < lbl_803D617C.count; i++) {
                Light* light = lbl_803D617C.lights[i];
                if (light->type == kLight_Ambient && (light->flags & kLight_On)) {
                    APPEND_LIGHT(set, ambientCount, 0x08, light);
                }
            }
            set->flags |= kLightSet_Ambient;
        }
    } else {
        set->flags |= kLightSet_Ambient;
    }
    if (mask & kLightMask_Point) {
        if (lbl_803D617C.pointCount <= kMaxLights) {
            for (i = 0; i < lbl_803D617C.count; i++) {
                Light* light = lbl_803D617C.lights[i];
                if (light->type == kLight_Point && (light->flags & kLight_On)) {
                    APPEND_LIGHT(set, pointCount, 0x1C, light);
                }
            }
            set->flags |= kLightSet_Point;
        }
    } else {
        set->flags |= kLightSet_Point;
    }
    if (mask & kLightMask_Directional) {
        if (lbl_803D617C.directionalCount <= kMaxLights) {
            for (i = 0; i < lbl_803D617C.count; i++) {
                Light* light = lbl_803D617C.lights[i];
                if (light->type == kLight_Directional && (light->flags & kLight_On)) {
                    APPEND_LIGHT(set, directionalCount, 0x38, light);
                }
            }
            set->flags |= kLightSet_Directional;
        }
    } else {
        set->flags |= kLightSet_Directional;
    }
}

// Chooses the nearest lights for an instance at pos. A posed instance gets at most two dynamic lights.
void LightSet__Update(LightSet* set, Vec3f* pos, U32 mask, int posed)
{
    unsigned i;
    if (!lbl_803D617C.IsActive()) return;
    lbl_803D61B8 = *pos;
    lbl_80406074 = mask;
    if (set->flags & kLightSet_Ambient) {
        for (i = 0; i < set->ambientCount; i++)
            AMBIENT_DIST(set, i) = DistSq(AMBIENT_LIGHT(set, i)->pos, lbl_803D61B8);
    }
    // Dynamic lights are point lights: while there are any, the choice is made again.
    if (set->flags & kLightSet_Point) {
        if (lbl_803D617C.dynamicCount) set->flags &= ~kLightSet_Point;
    } else if (lbl_803D617C.dynamicCount == 0 && lbl_803D617C.pointCount <= 2) {
        LightSet__Fill(set, mask);
    }
    if (set->flags == (kLightSet_Ambient | kLightSet_Point | kLightSet_Directional | kLightSet_Filled)) return;
    if (!(set->flags & kLightSet_Ambient)) {
        for (i = 0; i < kMaxAmbientLights; i++) AMBIENT_DIST(set, i) = 3.39e38f;
        set->ambientCount = 0;
    }
    if (!(set->flags & kLightSet_Point) || lbl_803D617C.dynamicCount) {
        for (i = 0; i < kMaxLights; i++) POINT_DIST(set, i) = 3.39e38f;
        set->pointCount = 0;
    }
    if (!(set->flags & kLightSet_Directional)) {
        for (i = 0; i < kMaxLights; i++) DIRECTIONAL_DIST(set, i) = 3.39e38f;
        set->directionalCount = 0;
    }
    int max = 3;
    if (posed) max = 2;
    for (i = 0; i < lbl_803D617C.count; i++) {
        Light* light = lbl_803D617C.lights[i];
        if (light->flags & kLight_On) LightSet__InsertLight(set, 2, light);
    }
    for (i = 0; i < lbl_803D617C.dynamicCount; i++) {
        Light* light = lbl_803D617C.Dynamic(i);
        if (light->flags & kLight_On) LightSet__InsertLight(set, max, light);
    }
}

// Inserts a light into its list, which is sorted by distance. `max` is the limit for point lights.
// Quirk of the original: all types are tested against the mask bit of the point lights.
void LightSet__InsertLight(LightSet* set, int max, Light* light)
{
    float dist = DistSq(light->Pos(), lbl_803D61B8);
    switch (light->type) {
    case kLight_Point:
        if (lbl_804057F8 && (lbl_80406074 & kLightMask_Point) && !(set->flags & kLightSet_Point)) {
            int n = Min(max, set->pointCount + 1);
            for (int i = 0; i < n; i++) {
                if (!(POINT_DIST(set, i) < dist)) {
                    if (i < max - 1) {
                        for (int j = max - 1; j > i; j--) set->point[j] = set->point[j - 1];
                    }
                    POINT_LIGHT(set, i) = light;
                    POINT_DIST(set, i) = dist;
                    set->pointCount = Min(set->pointCount + 1, max);
                    break;
                }
            }
        }
        break;
    case kLight_Directional:
        if ((lbl_80406074 & kLightMask_Point) && !(set->flags & kLightSet_Directional)) {
            unsigned n = Min(kMaxLights, set->directionalCount + 1);
            for (unsigned i = 0; i < n; i++) {
                if (!(DIRECTIONAL_DIST(set, i) < dist)) {
                    if (i < kMaxLights - 1) {
                        for (int j = i + 1; j != 0; j--) set->directional[j] = set->directional[j - 1];
                    }
                    DIRECTIONAL_LIGHT(set, i) = light;
                    DIRECTIONAL_DIST(set, i) = dist;
                    set->directionalCount = Min(set->directionalCount + 1, kMaxLights);
                    break;
                }
            }
        }
        break;
    case kLight_Ambient:
        if (!(lbl_80406074 & kLightMask_Point) || (set->flags & kLightSet_Ambient)) break;
        {
            unsigned n = Min(kMaxAmbientLights, set->ambientCount + 1);
            for (unsigned i = 0; i < n; i++) {
                if (!(AMBIENT_DIST(set, i) < dist)) {
                    if (i < kMaxAmbientLights - 1) {
                        for (int j = i + 1; j != 0; j--) set->ambient[j] = set->ambient[j - 1];
                    }
                    AMBIENT_LIGHT(set, i) = light;
                    AMBIENT_DIST(set, i) = dist;
                    set->ambientCount = Min(set->ambientCount + 1, kMaxAmbientLights);
                    break;
                }
            }
        }
        break;
    }
}

// Loads the lights of a set into the hardware. Two ambient lights are blended by their distance.
// A posed instance is lit by point lights only when the camera is nearer than 25 units and the light is not too weak.
void LightSet__Apply(LightSet* set, int posed, float scale, float viewDistance)
{
    int slot = 0;
    if (lbl_803D617C.count == 0 && lbl_803D617C.dynamicCount == 0) return;
    if (set->ambientCount) {
        if (set->ambientCount > 1) {
            float d0 = set->ambient[0].dist, d1 = set->ambient[1].dist;
            float sum = d0 + d1;
            ColorF color;
            color = set->ambient[0].light->color * (d1 / sum) + set->ambient[1].light->color * (d0 / sum);
            Vec3f ambient;
            ambient = color.Rgb();
            HwLight__SetAmbient(&ambient);
        } else {
            Vec3f ambient;
            ambient = set->ambient[0].light->color.Rgb();
            HwLight__SetAmbient(&ambient);
        }
    } else {
        Vec3f ambient;
        ambient = lbl_803A8D18;
        HwLight__SetAmbient(&ambient);
    }
    unsigned i;
    for (i = 0; i < set->pointCount; i++) {
        if (posed) {
            if (!(viewDistance >= 25.0f)) {
                Light* light = POINT_LIGHT(set, i);
                if (!(light->quadraticAttenuation * light->quadraticAttenuation * POINT_DIST(set, i) >= lbl_804057FC))
                    HwLight__LoadLevelLight(slot++, light, scale);
            }
        } else {
            HwLight__LoadLevelLight(slot, POINT_LIGHT(set, i), scale);
            slot++;
        }
    }
    for (i = 0; i < set->directionalCount; i++, slot++) HwLight__LoadLevelLight(slot, set->directional[i].light, scale);
    LightMgr__DisableHwLightsFrom(&lbl_803D617C, slot);
}

}

static inline void InitList(Array<Light*>& list, int cap, int grow, int count, int owns)
{
    list.data = new Light*[cap];
    list.cap = cap;
    list.clearOnFree = count;
    list.f14 = owns;
    list.grow = grow;
    list.count = count;
}

extern "C" {

LightMgr* LightMgr__Construct(LightMgr* self)
{
    InitList(self->dynamicLights, 0x30, 0x30, 0, 1);
    self->dynamicCount = 0;
    self->directionalCount = 0;
    self->pointCount = 0;
    self->ambientCount = 0;
    self->count = 0;
    self->loaded = 0;
    self->lights = 0;
    self->dynamicSerial = 0;
    self->enabled = 0;
    return self;
}

void LightMgr__Destroy(LightMgr* self, int flags)
{
    LightMgr__Clear(self);
    self->dynamicLights.~Array();
    if (flags & 1) delete (void*)self;
}

void LightMgr__Clear(LightMgr* self)
{
    self->dynamicCount = 0;
    self->directionalCount = 0;
    self->pointCount = 0;
    self->ambientCount = 0;
    self->count = 0;
    self->loaded = 0;
    self->lights = 0;
    self->enabled = 0;
}

// Takes the lights of the level file, chunk 0x200 "1000": switches them on, multiplies the colours by the intensity
// and counts them by type.
void LightMgr__LoadLevelLights(LightMgr* self)
{
    self->count = 0;
    if (self->loaded) return;
    LightChunk* chunk = (LightChunk*)dblFindSection(0x200, "1000", gLevelDbl[0], 0);
    if (!chunk) return;
    self->lights = chunk->lights;
    self->count = chunk->count;
    self->loaded = 1;
    self->enabled = 1;
    for (U32 i = 0; i < self->count; i++) {
        Light* light = self->lights[i];
        switch (light->type) {
        case kLight_Point:
            light->flags |= kLight_On;
            light->color = (light->color * light->intensity).Ref();
            self->pointCount++;
            break;
        case kLight_Directional:
            light->flags |= kLight_On;
            NormFast(light->dir);
            light->color = (light->color * light->intensity).Ref();
            self->directionalCount++;
            break;
        case kLight_Ambient:
            light->flags |= kLight_On;
            self->ambientCount++;
            break;
        }
    }
}

// Debug: draws a line in its colour from the instance to each light of the set.
void LightSet__DebugDraw(LightSet* set, int posed, Vec3f* from, U32)
{
    if (!lbl_80405800) return;
    unsigned i;
    for (i = 0; i < set->pointCount; i++) {
        Light* light = POINT_LIGHT(set, i);
        float dist = POINT_DIST(set, i);
        Vec3f pos;
        pos = light->pos;
        ColorF color = light->color;
        float attenuation = light->quadraticAttenuation * light->quadraticAttenuation * dist;
        if (!posed || !(attenuation >= lbl_804057FC)) {
            Vec3f rgb = *(Vec3f*)&color;
            Vec3f line;
            line = rgb;
            DebugDraw__LineRgb(from, &pos, &line);
        }
    }
    for (i = 0; i < set->directionalCount; i++) {
        Light* light = set->directional[i].light;
        Vec3f pos;
        pos = light->pos;
        ColorF color = light->color;
        Vec3f rgb = *(Vec3f*)&color;
        Vec3f line;
        line = rgb;
        DebugDraw__LineRgb(from, &pos, &line);
    }
}

}

static inline void SetName(Light* light, const char* name)
{
    memset(light->name, 0, sizeof(light->name));
    memcpy(light->name, name, strlen(name));
}
// Array::Insert with a test of the index: a wrong one appends.
static inline void InsertAt(Array<Light*>& list, int i, Light* const& light)
{
    if (i < 0 || i > list.count) i = list.count;
    list.Insert(i, light);
}

extern "C" {

// Adds a light that was made while the level runs. It starts switched off.
void LightMgr__AddDynamicLight(LightMgr* self, Light* light)
{
    char name[0x20];
    sprintf(name, "dynamic Light #%ld", self->dynamicSerial);
    SetName(light, name);
    light->intensity = 1.0f;
    light->flags &= ~kLight_On;
    InsertAt(self->dynamicLights, self->dynamicCount, light);
    self->Dynamic(self->dynamicCount) = light;
    self->dynamicCount++;
}

// Removes a dynamic light; the caller deletes it.
void LightMgr__RemoveDynamicLight(LightMgr* self, Light* light)
{
    if (light) {
        Array<Light*>& list = self->dynamicLights;
        for (int i = list.count - 1; i >= 0; i--) {
            if (self->Dynamic(i) == light) {
                self->dynamicLights.RemoveAt(i);
                self->dynamicCount--;
            }
        }
    }
}

}
