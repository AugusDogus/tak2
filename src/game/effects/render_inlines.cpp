// Small functions at the end of the unit of the render objects: place and alpha of ground shadows, place and axis of moving light
// glows, the tuning table of the sprite effects on water, the table of collision particles, and the unit's static construction.
#define OWNS_80308604
#include "game/functions.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/light.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/variables.h"
#include "game/water.h"
#include "math/geom.h"

// Shadow of an object: a textured quad that is laid on the ground below it.
struct GroundShadow : Instance {
    enum State { kFollows = 0, kPlaceOnce = 1, kPlaced = 2 };

    char unk_B0[0x48];
    F32 lift;                       // 0xF8, above the ground
    Vec3f scale;                    // 0xFC
    GP(Vec3f) ownerPos;             // 0x108
    GP(Mtx33) ownerRot;             // 0x10C
    S32 hasOffset;                  // 0x110
    Vec3f offset;                   // 0x114, relative to the owner
    F32 baseAlpha;                  // 0x120
    F32 heightAlpha;                // 0x124, from the height above the ground when the shadow was placed
    GP(F32) ownerAlpha;             // 0x128, may be 0
    F32 fade;                       // 0x12C
    F32 fadeRate;                   // 0x130, per second, 0 when no fade runs
    F32 fadeTarget;                 // 0x134
    S32 placement;                  // 0x138, State
    Vec3f normal;                   // 0x13C, of the ground
    S32 framesToKeep;               // 0x148, shown so long after the ground was lost
    F32 viewDistanceSq;             // 0x14C, 0: seen from everywhere
    F32 heightFadeStart;            // 0x150
    F32 heightFadeScale;            // 0x154, 1 / length of the fade, 0: no fade
    F32 viewFadeStart;              // 0x158
    F32 viewFadeScale;              // 0x15C

    int IsFadeDone() const { return fadeRate < 0.0f ? fade <= fadeTarget : fade >= fadeTarget; }
};
OFFSET_CHECK(GroundShadow, lift, 0xF8);
OFFSET_CHECK(GroundShadow, ownerPos, 0x108);
OFFSET_CHECK(GroundShadow, placement, 0x138);
OFFSET_CHECK(GroundShadow, viewFadeScale, 0x15C);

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
extern char lbl_8038B748[];         // vtable of the interface of the impact listeners

void BindFloat(TuningTable* table, F32* value, const char* name, float initial, float min, float max, int event)
    asm("CTuningSet__BindFloat");
void BindInt(TuningTable* table, S32* value, const char* name, int initial, int min, int max, int event) asm("DataVarInt");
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
        const F32* m = shadow->ownerRot->m;
        const Vec3f& offset = shadow->offset;
        const Vec3f* pos = shadow->ownerPos;
        *x = offset.x * m[0] + offset.y * m[3] + offset.z * m[6] + pos->x;
        *z = offset.x * m[2] + offset.y * m[5] + offset.z * m[8] + pos->z;
    } else {
        *x = shadow->ownerPos->x;
        *z = shadow->ownerPos->z;
    }
}

// Alpha of a shadow on ground at height groundY, seen from a distance (squared). It falls with the height of the owner above
// the ground and with the distance, and follows the running fade; a shadow that has faded out is hidden.
// Declared with a result, but returns none.
extern "C" int Render__UpdateProjectedObjectAlpha(GroundShadow* shadow, float groundY, float distanceSq)
{
    float alpha;
    if (shadow->heightFadeScale == 0.0f) {
        alpha = 1.0f;
    } else {
        float height = __builtin_fabsf(groundY - shadow->ownerPos->y);
        alpha = Clamp(1.0f - (height - shadow->heightFadeStart) * shadow->heightFadeScale, 0.0f, 1.0f);
    }
    if (shadow->placement == GroundShadow::kPlaceOnce) shadow->heightAlpha = alpha;
    if (distanceSq > shadow->viewFadeStart * shadow->viewFadeStart) {
        alpha *= 1.0f - (sqrtf(distanceSq) - shadow->viewFadeStart) * shadow->viewFadeScale;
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
    shadow->alpha = shadow->baseAlpha * alpha;
    if (shadow->ownerAlpha) shadow->alpha *= *shadow->ownerAlpha;
}

// Alpha of a shadow that stays where it was placed: only the distance changes it. Declared with a result, but returns none.
extern "C" int Render__UpdatePlacedObjectAlpha(GroundShadow* shadow, float distanceSq)
{
    if (!(distanceSq >= shadow->viewFadeStart * shadow->viewFadeStart)) {
        shadow->alpha = shadow->baseAlpha * shadow->heightAlpha;
    } else {
        float distance = sqrtf(distanceSq);
        float fade = 1.0f - (distance - shadow->viewFadeStart) * shadow->viewFadeScale;
        if (!(fade >= 0.0f)) fade = 0.0f;
        shadow->alpha = shadow->baseAlpha * shadow->heightAlpha * fade;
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
        BindInt(this, &values.layers[i].TextureIndex, NAME("TextureIndex"), 0, 1, 10, -1);
        BindInt(this, &values.layers[i].Count, NAME("Count"), 0, 1, 10, -1);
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
        BindInt(this, &values.layers[i].AlphaBlendFunc, NAME("AlphaBlendFunc"), 1, 10, 1, -1);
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

// Destructor of the interface of the impact listeners (lbl_803E02F4 is the list that passes impacts on to all of them).
void ImpactListener__dtor(void* self, int flags)
{
    OFF(void*, self, 0) = lbl_8038B748;
    if (flags & 1) delete self;
}

// Entry of the constructor table.
void fn_80309118() { fn_80307698(1, 0xffff); }

// Entry of the destructor table.
void fn_80309144() { fn_80307698(0, 0xffff); }
}
