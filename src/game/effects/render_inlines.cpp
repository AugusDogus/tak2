// Small functions of several effects: place and alpha of ground shadows, place and axis of moving light glows, the tuning table
// of the sprite effects on water, the table of collision particles, and the static construction of the world effects.
#include "game/functions.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/impact.h"
#include "game/light.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/variables.h"
#include "game/water.h"
#include "math/geom.h"

// MovingLightGlow::axis
enum GlowAxis {
    kGlowAxis_None = 0,
    kGlowAxis_X = 1,
    kGlowAxis_Y = 2,
    kGlowAxis_Z = 3,
    kGlowAxis_MinusX = 4,
    kGlowAxis_MinusY = 5,
    kGlowAxis_MinusX2 = 6           // the same as 4, probably meant to be -z
};

extern "C" {
extern char lbl_8038B0F8[];         // vtable of WaterWaveGenerator
extern char lbl_8038B748[];         // vtable of ImpactListener

void BindFloat(TuningTable* table, F32* value, const char* name, float initial, float min, float max, int event)
    asm("CTuningSet__BindFloat");
void TuningTable_dtor(TuningTable* self, int flags) asm("TuningTable__Destroy");
}

static inline void SetRow(Vec3f& v, const Mtx33& rot, int row)
{
    v.Set(rot.m[row * 3], rot.m[row * 3 + 1], rot.m[row * 3 + 2]);
}
static inline void Reverse(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }

// Where the shadow belongs, seen from above.
extern "C" void Render__GetProjectedObjectGroundXZ(GroundShadow* shadow, F32* x, F32* z)
{
    if (shadow->hasOffset) {
        const F32* m = shadow->rot->m;
        const Vec3f& offset = shadow->offset;
        const Vec3f* pos = shadow->pos;
        *x = offset.x * m[0] + offset.y * m[3] + offset.z * m[6] + pos->x;
        *z = offset.x * m[2] + offset.y * m[5] + offset.z * m[8] + pos->z;
    } else {
        *x = shadow->pos->x;
        *z = shadow->pos->z;
    }
}

// Alpha of a shadow on ground at height groundY, seen from a distance (squared). It falls with the height of the owner above
// the ground and with the distance, and follows the running fade; a shadow that has faded out is hidden.
extern "C" void Render__UpdateProjectedObjectAlpha(GroundShadow* shadow, float groundY, float distSq)
{
    float alpha;
    if (shadow->heightFadeScale == 0.0f) {
        alpha = 1.0f;
    } else {
        float height = __builtin_fabsf(groundY - shadow->pos->y);
        alpha = Clamp(1.0f - (height - shadow->heightFadeStart) * shadow->heightFadeScale, 0.0f, 1.0f);
    }
    if (shadow->mode == kShadowPlaceOnce) shadow->heightFade = alpha;
    if (distSq > shadow->distFadeStart * shadow->distFadeStart) {
        alpha *= 1.0f - (sqrtf(distSq) - shadow->distFadeStart) * shadow->distFadeScale;
    }
    if (shadow->fadeRate != 0.0f) {
        shadow->fade += shadow->fadeRate * gTime.dt;
        GroundShadow__ClearHiddenFlag(shadow);
        if (shadow->IsFadeDone()) {
            shadow->fadeRate = 0.0f;
            shadow->fade = shadow->fadeTarget;
            if (shadow->fade == 0.0f) GroundShadow__SetHiddenFlag(shadow);
        }
    }
    alpha *= shadow->fade;
    shadow->alpha = shadow->strength * alpha;
    if (shadow->ownerAlpha) shadow->alpha *= *shadow->ownerAlpha;
}

// Alpha of a shadow that stays where it was placed: only the distance changes it.
extern "C" void Render__UpdatePlacedObjectAlpha(GroundShadow* shadow, float distSq)
{
    if (!(distSq >= shadow->distFadeStart * shadow->distFadeStart)) {
        shadow->alpha = shadow->strength * shadow->heightFade;
    } else {
        float distance = sqrtf(distSq);
        float fade = 1.0f - (distance - shadow->distFadeStart) * shadow->distFadeScale;
        if (!(fade >= 0.0f)) fade = 0.0f;
        shadow->alpha = shadow->strength * shadow->heightFade * fade;
    }
}

// Position of a moving glow.
extern "C" Vec3f LightGlowSet__GetGlowPosition(LightGlowSet* self, MovingLightGlow* glow)
{
    if (!glow->attached) return *glow->pos;
    const Vec3f& v = glow->local;
    const Mtx33& rot = *glow->rot;
    const Vec3f& pos = *glow->pos;
    Vec3f place(v.x * rot.m[0] + v.y * rot.m[3] + v.z * rot.m[6] + pos.x,
                v.x * rot.m[1] + v.y * rot.m[4] + v.z * rot.m[7] + pos.y,
                v.x * rot.m[2] + v.y * rot.m[5] + v.z * rot.m[8] + pos.z);
    return place;
}

// Direction a moving glow shines in, zero when it shines all around.
extern "C" Vec3f LightGlowSet__GetGlowDirection(LightGlowSet* self, MovingLightGlow* glow)
{
    Vec3f dir;
    switch (glow->axis) {
    case kGlowAxis_None: dir.Set(0.0f, 0.0f, 0.0f); break;
    case kGlowAxis_X: SetRow(dir, *glow->rot, 0); break;
    case kGlowAxis_Y: SetRow(dir, *glow->rot, 1); break;
    case kGlowAxis_Z: SetRow(dir, *glow->rot, 2); break;
    case kGlowAxis_MinusY:
        SetRow(dir, *glow->rot, 1);
        Reverse(dir);
        break;
    case kGlowAxis_MinusX:
    case kGlowAxis_MinusX2:
        SetRow(dir, *glow->rot, 0);
        Reverse(dir);
        break;
    }
    return dir;
}

// Destructor of WaterWaveGenerator.
extern "C" void WaterWaveGenerator__dtor(WaterWaveGenerator* self, int flags)
{
    OFF(void*, self, 0x28) = lbl_8038B0F8;
    if (flags & 1) delete (void*)self;
}

void WaterWaveGenerator::WaterWaveGenerator_v03() {}

// Destructor of SpriteEffectVars, made by the compiler: it only passes on to the base.
extern "C" void SpriteEffectVars__dtor(SpriteEffectVars* self, int flags) { TuningTable_dtor(self, flags); }

// The names in the file are "Sprite0_TextureIndex" and so on.
void SpriteEffectVars::Register()
{
#define NAME(field) SpriteEffectVars__LayerFieldName(field, i)
    for (int i = 0; i < 3; i++) {
        DataVarInt(this, &values.layers[i].TextureIndex, NAME("TextureIndex"), 0, 1, 10, -1);
        DataVarInt(this, &values.layers[i].Count, NAME("Count"), 0, 1, 10, -1);
        BindFloat(this, &values.layers[i].RandRadius, NAME("RandRadius"), 0.0f, 0.0f, 3.0f, -1);
        BindFloat(this, &values.layers[i].Duration, NAME("Duration"), 1.0f, 0.0f, 2.0f, -1);
        BindFloat(this, &values.layers[i].ScaleAttackTime, NAME("ScaleAttackTime"), 0.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].ScaleSustainTime, NAME("ScaleSustainTime"), 1.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].InitialScale, NAME("InitialScale"), 0.0f, 0.0f, 0.0f, -1);
        BindFloat(this, &values.layers[i].SustainScale, NAME("SustainScale"), 0.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].FinalScale, NAME("FinalScale"), 0.0f, 0.0f, 0.0f, -1);
        BindFloat(this, &values.layers[i].AlphaAttackTime, NAME("AlphaAttackTime"), 0.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].AlphaSustainTime, NAME("AlphaSustainTime"), 1.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].InitialAlpha, NAME("InitialAlpha"), 1.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].SustainAlpha, NAME("SustainAlpha"), 1.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].FinalAlpha, NAME("FinalAlpha"), 1.0f, 0.0f, 1.0f, -1);
        BindFloat(this, &values.layers[i].VelAdj, NAME("VelAdj"), 0.0f, -1.0f, 1.0f, -1);
        DataVarInt(this, &values.layers[i].AlphaBlendFunc, NAME("AlphaBlendFunc"), 1, 10, 1, -1);
        BindFloat(this, &values.layers[i].InitialRotation, NAME("InitialRotation"), 0.0f, -180.0f, 180.0f, -1);
        BindFloat(this, &values.layers[i].InitialRotationRandomness, NAME("InitialRotationRandomness"), 180.0f, 0.0f, 180.0f, -1);
        BindFloat(this, &values.layers[i].RotationSpeed, NAME("RotationSpeed"), 0.0f, -720.0f, 720.0f, -1);
        BindFloat(this, &values.layers[i].RotationSpeedRandomness, NAME("RotationSpeedRandomness"), 0.0f, 0.0f, 720.0f, -1);
    }
#undef NAME
}

void SpriteEffectVars::HandleEvent(int id, void* data, CActor* sender) {}

int SpriteEffectVars::GetDataSize() { return sizeof(values); }

extern "C" {
// Slots 3 (Load) and 7 (GetCell) of the editor side of the table of collision particles. A cell has two bytes.
int CollPartTable__Load_803090A8(RecordTable<U16>* self, char* name) { return CollPartTable__Load_80306D80(self, name); }

U16* CollPartTable__GetCell(RecordTable<U16>* self, int row, int column) { return &self->cells[row * self->columnCount + column]; }

// Destructor of ImpactListener.
void ImpactListener__dtor(ImpactListener* self, int flags)
{
    OFF(void*, self, 0) = lbl_8038B748;
    if (flags & 1) delete (void*)self;
}

// Entry of the constructor table.
void fn_80309118() { fn_80307698(1, 0xffff); }

// Entry of the destructor table.
void fn_80309144() { fn_80307698(0, 0xffff); }
}
