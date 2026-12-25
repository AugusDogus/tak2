// The lights that shine on an instance (LightSet), and the lights of the level (LightMgr).
#include "game/functions.h"
#include "game/files.h"
#include "game/light.h"
#include "game/model.h"
#include "game/offset.h"
#include "math/geom.h"

enum { kMaxAmbientLights = 2, kMaxLights = 3 };


extern "C" {
LightMgr gLightMgr;
Vec3f gLitPosition;                 // the place that is lit
U32 gLitMask;                       // light mask of the instance
S32 gPointLightsOn = 1;             // point lights are on
F32 gMaxLightAttenuation = 60.0f;   // a light that is attenuated more than this is left out
S32 gDrawLightLines = 0;            // draw lines to the lights in use
}
static F32 noAmbient[3] = { 0.0f, 0.0f, 0.0f };     // ambient colour without ambient lights: black
static F32 unusedColor[3] = { 0.0f, 0.0f, 0.0f };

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
void LightSet__Fill(LightSet* self, U32 mask)
{
    self->flags = 0;
    self->ambientCount = 0;
    self->pointCount = 0;
    self->directionalCount = 0;
    if (!gLightMgr.IsActive()) return;
    unsigned i;
    self->flags |= kLightSet_Filled;
    if (mask & kLightMask_Ambient) {
        if (gLightMgr.ambientCount <= kMaxAmbientLights) {
            for (i = 0; i < gLightMgr.count; i++) {
                Light* light = gLightMgr.lights[i];
                if (light->type == kLight_Ambient && (light->flags & kLight_On)) {
                    APPEND_LIGHT(self, ambientCount, 0x08, light);
                }
            }
            self->flags |= kLightSet_Ambient;
        }
    } else {
        self->flags |= kLightSet_Ambient;
    }
    if (mask & kLightMask_Point) {
        if (gLightMgr.pointCount <= kMaxLights) {
            for (i = 0; i < gLightMgr.count; i++) {
                Light* light = gLightMgr.lights[i];
                if (light->type == kLight_Point && (light->flags & kLight_On)) {
                    APPEND_LIGHT(self, pointCount, 0x1C, light);
                }
            }
            self->flags |= kLightSet_Point;
        }
    } else {
        self->flags |= kLightSet_Point;
    }
    if (mask & kLightMask_Directional) {
        if (gLightMgr.directionalCount <= kMaxLights) {
            for (i = 0; i < gLightMgr.count; i++) {
                Light* light = gLightMgr.lights[i];
                if (light->type == kLight_Directional && (light->flags & kLight_On)) {
                    APPEND_LIGHT(self, directionalCount, 0x38, light);
                }
            }
            self->flags |= kLightSet_Directional;
        }
    } else {
        self->flags |= kLightSet_Directional;
    }
}

// Chooses the nearest lights for an instance at pos. A posed instance gets at most two dynamic lights.
void LightSet__Update(LightSet* self, Vec3f* pos, U32 mask, int posed)
{
    unsigned i;
    if (!gLightMgr.IsActive()) return;
    gLitPosition = *pos;
    gLitMask = mask;
    if (self->flags & kLightSet_Ambient) {
        for (i = 0; i < self->ambientCount; i++)
            AMBIENT_DIST(self, i) = DistSq(AMBIENT_LIGHT(self, i)->pos, gLitPosition);
    }
    // Dynamic lights are point lights: while there are any, the choice is made again.
    if (self->flags & kLightSet_Point) {
        if (gLightMgr.dynamicCount) self->flags &= ~kLightSet_Point;
    } else if (gLightMgr.dynamicCount == 0 && gLightMgr.pointCount <= 2) {
        LightSet__Fill(self, mask);
    }
    if (self->flags == (kLightSet_Ambient | kLightSet_Point | kLightSet_Directional | kLightSet_Filled)) return;
    if (!(self->flags & kLightSet_Ambient)) {
        for (i = 0; i < kMaxAmbientLights; i++) AMBIENT_DIST(self, i) = 3.39e38f;
        self->ambientCount = 0;
    }
    if (!(self->flags & kLightSet_Point) || gLightMgr.dynamicCount) {
        for (i = 0; i < kMaxLights; i++) POINT_DIST(self, i) = 3.39e38f;
        self->pointCount = 0;
    }
    if (!(self->flags & kLightSet_Directional)) {
        for (i = 0; i < kMaxLights; i++) DIRECTIONAL_DIST(self, i) = 3.39e38f;
        self->directionalCount = 0;
    }
    int max = 3;
    if (posed) max = 2;
    for (i = 0; i < gLightMgr.count; i++) {
        Light* light = gLightMgr.lights[i];
        if (light->flags & kLight_On) LightSet__InsertLight(self, 2, light);
    }
    for (i = 0; i < gLightMgr.dynamicCount; i++) {
        Light* light = gLightMgr.Dynamic(i);
        if (light->flags & kLight_On) LightSet__InsertLight(self, max, light);
    }
}

// Inserts a light into its list, which is sorted by distance. `max` is the limit for point lights.
// Quirk of the original: all types are tested against the mask bit of the point lights.
void LightSet__InsertLight(LightSet* self, int max, Light* light)
{
    float dist = DistSq(light->Pos(), gLitPosition);
    switch (light->type) {
    case kLight_Point:
        if (gPointLightsOn && (gLitMask & kLightMask_Point) && !(self->flags & kLightSet_Point)) {
            int n = Min(max, self->pointCount + 1);
            for (int i = 0; i < n; i++) {
                if (!(POINT_DIST(self, i) < dist)) {
                    if (i < max - 1) {
                        for (int j = max - 1; j > i; j--) self->point[j] = self->point[j - 1];
                    }
                    POINT_LIGHT(self, i) = light;
                    POINT_DIST(self, i) = dist;
                    self->pointCount = Min(self->pointCount + 1, max);
                    break;
                }
            }
        }
        break;
    case kLight_Directional:
        if ((gLitMask & kLightMask_Point) && !(self->flags & kLightSet_Directional)) {
            unsigned n = Min(kMaxLights, self->directionalCount + 1);
            for (unsigned i = 0; i < n; i++) {
                if (!(DIRECTIONAL_DIST(self, i) < dist)) {
                    if (i < kMaxLights - 1) {
                        for (int j = i + 1; j != 0; j--) self->directional[j] = self->directional[j - 1];
                    }
                    DIRECTIONAL_LIGHT(self, i) = light;
                    DIRECTIONAL_DIST(self, i) = dist;
                    self->directionalCount = Min(self->directionalCount + 1, kMaxLights);
                    break;
                }
            }
        }
        break;
    case kLight_Ambient:
        if (!(gLitMask & kLightMask_Point) || (self->flags & kLightSet_Ambient)) break;
        {
            unsigned n = Min(kMaxAmbientLights, self->ambientCount + 1);
            for (unsigned i = 0; i < n; i++) {
                if (!(AMBIENT_DIST(self, i) < dist)) {
                    if (i < kMaxAmbientLights - 1) {
                        for (int j = i + 1; j != 0; j--) self->ambient[j] = self->ambient[j - 1];
                    }
                    AMBIENT_LIGHT(self, i) = light;
                    AMBIENT_DIST(self, i) = dist;
                    self->ambientCount = Min(self->ambientCount + 1, kMaxAmbientLights);
                    break;
                }
            }
        }
        break;
    }
}

// Loads the lights of a set into the hardware. Two ambient lights are blended by their distance.
// A posed instance is lit by point lights only when the camera is nearer than 25 units and the light is not too weak.
void LightSet__Apply(LightSet* self, int posed, float scale, float viewDistance)
{
    int slot = 0;
    if (gLightMgr.count == 0 && gLightMgr.dynamicCount == 0) return;
    if (self->ambientCount) {
        if (self->ambientCount > 1) {
            float d0 = self->ambient[0].dist, d1 = self->ambient[1].dist;
            float sum = d0 + d1;
            ColorF color;
            color = self->ambient[0].light->color * (d1 / sum) + self->ambient[1].light->color * (d0 / sum);
            Vec3f ambient;
            ambient = color.Rgb();
            HwLight__SetAmbient(&ambient);
        } else {
            Vec3f ambient;
            ambient = self->ambient[0].light->color.Rgb();
            HwLight__SetAmbient(&ambient);
        }
    } else {
        Vec3f ambient;
        ambient = *(Vec3f*)noAmbient;
        HwLight__SetAmbient(&ambient);
    }
    unsigned i;
    for (i = 0; i < self->pointCount; i++) {
        if (posed) {
            if (!(viewDistance >= 25.0f)) {
                Light* light = POINT_LIGHT(self, i);
                if (!(light->quadraticAttenuation * light->quadraticAttenuation * POINT_DIST(self, i) >= gMaxLightAttenuation))
                    HwLight__LoadLevelLight(slot++, light, scale);
            }
        } else {
            HwLight__LoadLevelLight(slot, POINT_LIGHT(self, i), scale);
            slot++;
        }
    }
    for (i = 0; i < self->directionalCount; i++, slot++) HwLight__LoadLevelLight(slot, self->directional[i].light, scale);
    LightMgr__DisableHwLightsFrom(&gLightMgr, slot);
}

// Dropped by the linker of the original, which kept its constants. The code is a guess.
float LightSet__Dropped1(Light* light, float distSq)
{
    if (distSq == 0.0f) return 1.0f;
    float falloff = light->quadraticAttenuation * light->quadraticAttenuation;
    if (falloff < 1e-5f) return 10000.0f;
    return 2.0f / (falloff * distSq);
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

LightMgr::LightMgr()
{
    InitList(dynamicLights, 0x30, 0x30, 0, 1);
    dynamicCount = 0;
    directionalCount = 0;
    pointCount = 0;
    ambientCount = 0;
    count = 0;
    loaded = 0;
    lights = 0;
    dynamicSerial = 0;
    enabled = 0;
}

LightMgr::~LightMgr()
{
    LightMgr__Clear(this);
}

extern "C" {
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
    LightChunk* chunk = (LightChunk*)dblFindSection(0x200, "1000", gDataPath.database, 0);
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

// Dropped by the linker of the original, which kept its constants. The code is a guess.
void LightMgr__Dropped1(Light* light)
{
    light->intensityNoise = 0.1f;
    light->jitter = 0.2f;
    light->jitterCm = 0.05f;
}

// Debug: draws a line in its colour from the instance to each light of the set.
void LightSet__DebugDraw(LightSet* self, int posed, Vec3f* from, U32)
{
    if (!gDrawLightLines) return;
    unsigned i;
    for (i = 0; i < self->pointCount; i++) {
        Light* light = POINT_LIGHT(self, i);
        float dist = POINT_DIST(self, i);
        Vec3f pos;
        pos = light->pos;
        ColorF color = light->color;
        float attenuation = light->quadraticAttenuation * light->quadraticAttenuation * dist;
        if (!posed || !(attenuation >= gMaxLightAttenuation)) {
            Vec3f rgb = *(Vec3f*)&color;
            Vec3f line;
            line = rgb;
            DebugDraw__LineRgb(*from, pos, line);
        }
    }
    for (i = 0; i < self->directionalCount; i++) {
        Light* light = self->directional[i].light;
        Vec3f pos;
        pos = light->pos;
        ColorF color = light->color;
        Vec3f rgb = *(Vec3f*)&color;
        Vec3f line;
        line = rgb;
        DebugDraw__LineRgb(*from, pos, line);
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

// Dropped by the linker of the original, which kept its constants. The code is a guess.
float LightMgr__Dropped2(LightMgr* self, const Vec3f* pos)
{
    float best = 3.39e38f;
    for (unsigned i = 0; i < self->count; i++) {
        Light* light = self->lights[i];
        if (light->intensity <= 0.0f) continue;
        float distSq = DistSq(light->pos, *pos);
        if (distSq < best) best = distSq;
    }
    return 1.0f / best;
}

}
