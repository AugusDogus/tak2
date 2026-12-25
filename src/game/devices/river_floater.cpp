// CRiverFloater, driftwood and other things that float down a river, sink after a time and disappear.
#define OWNS_800DA920
#include "game/functions.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/floating_body.h"
#include "math/geom.h"

extern "C" {
extern U32 lbl_80405708;            // event groups for the removal of an ignored actor
CActor* NearestAvatar(Vec3f* pos) asm("FindNearestAvatar");
}

CRiverFloater::CRiverFloater() : body(this, &tuning)
{
    AvatarFloatTuning* t = &tuning;
    AvatarFloatTuning__SetDefaults((char*)t);
    t->CollisionLayer = 1;
    t->HardSurface = 0;
    activeLOD = 5;
    lifeTime = 3.0f;
    age = 0.0f;
    unk_5E4 = 0;
    unk_5E8 = 0;
    removing = 0;
    started = 0;
}

CRiverFloater::~CRiverFloater() {}

// Setup: does not collide with the avatar that is nearest.
int CRiverFloater::Simple_v45()
{
    if (!CSimple::Simple_v45()) return 0;
    Vec3f from = pos;
    CSimple* avatar = (CSimple*)NearestAvatar(&from);
    ActorInterface* target = avatar;
    ignoreInterface = target;
    if (target) {
        ignoreActor = target->ActorInterface_v05();
        CActor* actor = ignoreInterface->ActorInterface_v05();
        U32 events = lbl_80405708;
        ignoredActor = actor;
        if (events) actor->deathEvents |= events;
    } else {
        ignoreActor = 0;
        ignoredActor = 0;
    }
    return 1;
}

extern "C" {
void CRiverFloater__SetLifeTime(CRiverFloater* self, float seconds) { self->lifeTime = seconds; }

// The river of the exploder that made it.
void CRiverFloater__SetRiverId(CRiverFloater* self, int river) { self->unk_5E8 = river; }
}

void CRiverFloater::Protagonist_v25(F32 dt)
{
    body.Start();
    if (!started) {
        int on = 1;
        envActive = on;
        envActiveLocked = on;
        CSimple__UpdateCollisionMask(this);
        started = on;
    }
}

static inline float Submersion(const FloatingBody& body) { return body.submersion; }
// Adds an impulse, given for 1/30 s, to the force of a step of dt seconds.
static inline void AddImpulse(FloatingBody& body, const Vec3f& impulse, float dt) { body.force += impulse * 0.03333f * (1.0f / dt); }
static inline void Remove(CRiverFloater* self)
{
    if (!self->removing) {
        CActor__MarkForDeath(self, 0.1f);
        self->removing = 1;
    }
}

// Pulled down for 4 seconds after its life time, then removed. A floater far below the surface is removed at once.
void CRiverFloater::Protagonist_v26(F32 dt)
{
    if (!(Abs(dt) < 1e-7f)) {
        age += dt;
        if (!(age < lifeTime)) {
            if (!(age < lifeTime + 4.0f)) {
                Remove(this);
            } else {
                AddImpulse(body, Vec3f(0.0f, -1.0f, 0.0f), dt);
            }
        }
    }
    if (!removing) body.Step(dt);
    if (Submersion(body) > 40.0f) Remove(this);
}
