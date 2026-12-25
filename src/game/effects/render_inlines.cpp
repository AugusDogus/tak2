// Inline functions of several effects that the original defines behind the code that calls them, so that the calls stay calls: the
// place and alpha of ground shadows, and the place and axis of moving light glows.
#include "game/functions.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/light.h"
#include "game/model.h"
#include "math/geom.h"

static inline void SetRow(Vec3f& v, const Mtx33& rot, int row)
{
    v.Set(rot.m[row * 3], rot.m[row * 3 + 1], rot.m[row * 3 + 2]);
}
static inline void Reverse(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }

// Where the shadow belongs, seen from above.
extern "C" inline void GroundShadow__GetGroundXZ(GroundShadow* shadow, F32* x, F32* z)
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
extern "C" inline void GroundShadow__UpdateAlpha(GroundShadow* shadow, float groundY, float distSq)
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
extern "C" inline void GroundShadow__UpdatePlacedAlpha(GroundShadow* shadow, float distSq)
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
extern "C" inline Vec3f LightGlowSet__GetGlowPosition(LightGlowSet* self, MovingLightGlow* glow)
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
extern "C" inline Vec3f LightGlowSet__GetGlowDirection(LightGlowSet* self, MovingLightGlow* glow)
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
