// CRiverRunWoody, a Woody in a kayak on the river levels: construction and setup.
#include "game/functions.h"
#include "game/array.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/floating_body.h"
#include "game/offset.h"
#include "game/tuning.h"
#include "game/variables.h"

extern "C" {
// The vtables that this file emits with the destructor.
extern const char vtable[] asm("_vt.14CRiverRunWoody");
extern const char vtableActorInterface[] asm("_vt.14CRiverRunWoody.14ActorInterface");
extern const char vtableEventHandler[] asm("_vt.14CRiverRunWoody.12EventHandler");
extern const char vtablePathFollower[] asm("_vt.14CRiverRunWoody.12PathFollower");

FloatingBody* InitFloatingBody(FloatingBody* self, CActor* actor, AvatarFloatTuning* tuning) asm("FloatingBody__ctor");
}

// The tuning table of the game, read from its file the first time.
static inline RiverRunWoodyVars* FindTuning_RiverRunWoodySetup(TuningTableList* tables, const char* name, const char* extension)
{
    RiverRunWoodyVars* table = (RiverRunWoodyVars*)TuningTable__FindByName(tables, name, sizeof(RiverRunWoodyTuning));
    if (!table) {
        table = new RiverRunWoodyVars;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table;
}

// Constructor. Written out because AvatarVoice has no declared constructor.
extern "C" CRiverRunWoody* CRiverRunWoody__ctor(CRiverRunWoody* self)
{
    CFighter__ctor(self);
    OFF(const void*, self, 0x190) = vtableActorInterface;
    OFF(const void*, self, 0x1AC) = vtableEventHandler;
    OFF(const void*, self, 0x4AC) = vtablePathFollower;
    OFF(const void*, self, 0x30) = vtable;
    InitFloatingBody(&self->body, self, &self->floatTuning);
    AvatarVoice__Construct(&self->voice, self);
    AvatarFloatTuning* t = &self->floatTuning;
    AvatarFloatTuning__SetDefaults(t);
    t->CollisionLayer = 1;
    t->HardSurface = 0;
    t->InverseAvatarMass = 2.1f;
    CRiverRunWoody* woody = self;
    gRiverRunWoodies.Add(woody);
    self->tuning = &FindTuning_RiverRunWoodySetup(gTuning, "RiverRunWoodies", "var")->values;
    self->deathStarted = 0;
    self->dieWanted = 0;
    self->onRiver = 0;
    return self;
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
