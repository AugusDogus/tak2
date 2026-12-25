// CRiverRunWoody, a Woody in a kayak on the river levels: construction and setup.
#include "game/functions.h"
#include "game/array.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/floating_body.h"
#include "game/river_things.h"
#include "game/tuning.h"
#include "game/tuning.h"
#include "game/variables.h"
#ifdef WHOLE_UNIT
#include "game/inline/river_run_woody_vars.h"
#endif

#ifdef WHOLE_UNIT
Array<GP(CRiverRunWoody)> gRiverRunWoodies(8);
#endif

CRiverRunWoody::CRiverRunWoody() : body(this, &floatTuning), voice(this)
{
    AvatarFloatTuning* t = &floatTuning;
    AvatarFloatTuning__SetDefaults(t);
    t->CollisionLayer = 1;
    t->HardSurface = 0;
    t->InverseAvatarMass = 2.1f;
    CRiverRunWoody* woody = this;
    gRiverRunWoodies.Add(woody);
    tuning = &GetTuningValues<RiverRunWoodyTuning>(gTuning, "RiverRunWoodies", "var");
    deathStarted = 0;
    dieWanted = 0;
    onRiver = 0;
}

CRiverRunWoody::~CRiverRunWoody()
{
    for (int i = 0; i < gRiverRunWoodies.count; i++) {
        if (gRiverRunWoodies[i] == this) {
            gRiverRunWoodies.RemoveAt(i);
            break;
        }
    }
}

static inline void ScaleY(Vec3f& v, float scale) { v.y *= scale; }

// Setup. Returns no value.
int CRiverRunWoody::Setup()
{
    CFighter::Setup();
    ScaleY(box.box.lo, tuning->collision_box_y_scale);
    ScaleY(box.box.hi, tuning->collision_box_y_scale);
}

void CRiverRunWoody::BeginStep(F32 dt)
{
    if (onRiver) {
        body.Start();
        collisionParticipating = 7;
        CSimple__UpdateCollisionMask(this);
        collisionLayers.v = 0x80000000;
        CSimple__UpdateCollisionMask(this);
    }
}
