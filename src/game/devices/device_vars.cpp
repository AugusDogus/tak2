// Tuning tables of the napalm, the trampolines and the river run Woodies, and the small inline functions of the devices:
// teeter, catapult, wheels, the tyre tables and the timer on the screen.
#include "game/functions.h"
#include "game/collision.h"
#include "game/devices.h"
#include "game/effect.h"
#include "game/surface_pairs.h"
#include "game/tuning.h"
#include "game/variables.h"
#include "game/vehicle.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/inline/placement_new.h"
#include "game/inline/helpers.h"

// The layout uses pixels of a 512 x 448 screen, the quads parts of the screen.
#define PIXEL_WIDTH (1.0f / 512.0f)
#define PIXEL_HEIGHT (1.0f / 448.0f)

// Picture of the timer that swings about a pivot (the class is in music_and_timer_scripts.cpp).
struct DeviceTimer {
    char unk_00[0x20];
    Vec3f pivot;                        // 0x20, parts of the screen
};

extern "C" {
void BindFloat(TuningTable* table, F32* value, const char* name, float initial, float min, float max, int event)
    asm("TuningTable__AddFloat");
void BindVector_DeviceVars(TuningTable* table, Vec3f* value, const char* name, float x, float y, float z, float minX, float minY, float minZ,
                float maxX, float maxY, float maxZ, int event) asm("TuningTable__AddVector");
void TuningTable_dtor(TuningTable* self, int flags) asm("TuningTable__Destroy");

}

CTeeter::~CTeeter() {}

inline Wheel::Wheel() {
    body = 0;
    mount.Set(0.0f, 0.0f, 0.0f);
    mountRot.SetIdentity();
    Wheel__SetSuspension(this, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f);
    Wheel__SetDrive(this, 1.0f, 1.0f, 0, 0.0f);
    Wheel__SetBrakeTorques(this, 0, 0.0f, 2.0f, 1.0f);
    Wheel__SetTravel(this, -1.0f, 1.0f, -1.0f);
    Wheel__SetBrake(this, 0.0f);
    Wheel__SetHoldAnyTorque(this, 0);
    Wheel__SetRollAnyForce(this, 0);
    Wheel__SetNeverSlide(this, 0);
    Wheel__Reset(this);
    track = 0;
}

// Constructor of a wheel with its bone.
extern "C" WheelSlot* WheelSlot__ctor(WheelSlot* self)
{
    new (&self->wheel) Wheel;
    return self;
}

ActorInterface* CCatapult::GetIgnoredInterface() { return 0; }

// Declared with a result, but returns none.
CActor* CCatapult::GetActor() {}

void CCatapult::Catapult_v49() {}

// The destructors of the tables were made by the compiler and only pass on to the base.
extern "C" void NapalmBlobVars__dtor(NapalmBlobVars* self, int flags) { TuningTable_dtor(self, flags); }

void NapalmBlobVars::Register() {
    BindFloat(this, &values.fStickiness, "fStickiness", 0.49f, 0.0f, 1.0f, -1);
    BindFloat(this, &values.fElasticity, "fElasticity", 0.0f, -1.0f, 1.0f, -1);
    BindFloat(this, &values.fTimeConstant, "fTimeConstant", 0.5f, 0.0f, 1.0f, -1);
    BindFloat(this, &values.fGravity, "fGravity", -9.8f, 0.0f, -19.6f, -1);
    BindFloat(this, &values.fAlpha, "fAlpha", 1.0f, 0.0f, 1.0f, -1);
    BindFloat(this, &values.fLifetime, "fLifetime", 40.0f, 0.0f, 100.0f, -1);
    BindFloat(this, &values.fShrinkTime, "fShrinkTime", 2.0f, 0.0f, 10.0f, -1);
}

int CRiverRunWoody::GetSaveSize() { return sizeof(onRiver); }

int CRiverRunWoody::SaveRestore(void* record, int save) {
    if (save) *(S32*)record = onRiver;
    else onRiver = *(S32*)record;
    return sizeof(onRiver);
}

#ifndef WHOLE_UNIT      // there it is GameTimer::GetCorners of music_and_timer_scripts.cpp
// Corners and texture coordinates of the part of the timer picture below `top` (a share of the height), turned about the pivot.
// The rectangle is in pixels, the corners are parts of the screen.
extern "C" void GameTimer__GetCorners(GameTimer* timer, const Mtx33* swing, Vec3f* corners, F32* uv, float x, float y, float width, float height,
                            float top) {
    DeviceTimer* self = (DeviceTimer*)timer;
    float x0 = x * PIXEL_WIDTH;
    float x1 = (x + width) * PIXEL_WIDTH;
    float y0 = (height * top + y) * PIXEL_HEIGHT;
    float y1 = (y + height) * PIXEL_HEIGHT;
    At(corners, 0).Set(x0, y0, 0.0f);
    At(corners, 1).Set(x1, y0, 0.0f);
    At(corners, 2).Set(x1, y1, 0.0f);
    At(corners, 3).Set(x0, y1, 0.0f);
    uv[0] = top; uv[1] = 0.0f;
    uv[2] = top; uv[3] = 1.0f;
    uv[4] = 1.0f; uv[5] = 1.0f;
    uv[6] = 1.0f; uv[7] = 0.0f;
    for (int i = 0; i < 4; i++) corners[i] = (corners[i] - self->pivot) * *swing + self->pivot;
}
#endif

#ifndef WHOLE_UNIT      // there they are those of TuningTableOf, partly in trampoline.cpp
typedef TuningTableOf<TrampolineTuning> TrampolineVars;
typedef TuningTableOf<TrampolineTarget> TrampolineTargetVars;

extern "C" void TrampolineVars__dtor(TrampolineVars* self, int flags) { TuningTable_dtor(self, flags); }

extern "C" void TrampolineTargetVars__dtor(TrampolineTargetVars* self, int flags) { TuningTable_dtor(self, flags); }

// The console changed a value: updates those that are computed from the frequency and the time constants.
extern "C" void TrampolineVars__HandleEvent(TrampolineVars* self, int id, void* data, CActor* sender) {
    self->values.decayRate = 1.0f / self->values.DecayTimeConstant;
    self->values.growRate = 1.0f / self->values.GrowTimeConstant;
    self->values.angularFrequency = self->values.Frequency * kTwoPi;
}

extern "C" void TrampolineVars__Register(TrampolineVars* self) {
    BindFloat(self, &self->values.EmptyMass, "EmptyMass", 0.0f, 0.0f, 100.0f, -1);
    BindFloat(self, &self->values.DefaultRiderMass, "DefaultRiderMass", 70.0f, 0.0f, 500.0f, -1);
    BindFloat(self, &self->values.RestPosition, "RestPosition", -0.25f, -1.0f, 0.0f, -1);
    BindFloat(self, &self->values.Frequency, "Frequency", 1.43f, 0.0f, 4.0f, 0);
    BindFloat(self, &self->values.DecayTimeConstant, "DecayTimeConstant", 0.7f, 0.0f, 5.0f, 0);
    BindFloat(self, &self->values.GrowTimeConstant, "GrowTimeConstant", 0.7f, 0.0f, 5.0f, 0);
    BindFloat(self, &self->values.AsymptoteSpeed, "AsymptoteSpeed", 15.0f, 0.0f, 20.0f, -1);
    BindFloat(self, &self->values.MaxSpeed, "MaxSpeed", 10.58f, 0.0f, 20.0f, -1);
    self->HandleEvent(0, 0, 0);
}

extern "C" void TrampolineTargetVars__Register(TrampolineTargetVars* self) {
    DataVarBool(self, &self->values.HasTarget, "HasTarget", 0, -1);
    BindVector_DeviceVars(self, &self->values.Target, "Target", 0.0f, 0.0f, 0.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, -1);
    BindFloat(self, &self->values.MinHeight, "MinHeight", 2.0f, 0.0f, 20.0f, -1);
    BindFloat(self, &self->values.MaxSpeed, "MaxSpeed", 10.0f, 0.0f, 50.0f, -1);
    BindFloat(self, &self->values.MaxMiss, "MaxMiss", 0.5f, 0.0f, 10.0f, -1);
}

#endif

extern "C" void RiverRunWoodyVars__dtor(RiverRunWoodyVars* self, int flags) { TuningTable_dtor(self, flags); }

void RiverRunWoodyVars::Register() {
    BindFloat(this, &values.min_distance_between_buddies, "min_distance_between_buddies", 2.0f, 0.0f, 4.0f, -1);
    BindFloat(this, &values.buddy_push_force, "buddy_push_force", 5.0f, 0.0f, 40.0f, -1);
    BindFloat(this, &values.far_push_force_with_tiki, "far_push_force_with_tiki", 10.0f, 0.0f, 40.0f, -1);
    BindFloat(this, &values.far_push_force, "far_push_force", 15.0f, 0.0f, 40.0f, -1);
    BindFloat(this, &values.near_push_force, "near_push_force", 25.0f, 0.0f, 40.0f, -1);
    BindFloat(this, &values.max_distance_aheadof_avatar, "max_distance_aheadof_avatar", 6.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.max_distance_behind_avatar, "max_distance_behind_avatar", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.max_distance_behind_avatar_with_tiki, "max_distance_behind_avatar_with_tiki", 8.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.min_distance_from_avatar, "min_distance_from_avatar", 1.0f, 0.0f, 10.0f, -1);
    BindFloat(this, &values.extreme_distance_from_avatar, "extreme_distance_from_avatar", 16.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.respawn_distance_from_avatar, "respawn_distance_from_avatar", 12.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.to_tak_push_force, "to_tak_push_force", 10.0f, 0.0f, 40.0f, -1);
    BindFloat(this, &values.attack_distance, "attack_distance", 2.0f, 0.0f, 5.0f, -1);
    DataVarInt(this, &values.chance_to_die_when_colliding, "chance_to_die_when_colliding", 0, 0, 100, -1);
    BindFloat(this, &values.tak_death_blossom_radius, "tak_death_blossom_radius", 2.0f, 0.0f, 10.0f, -1);
    BindFloat(this, &values.collision_box_y_scale, "collision_box_y_scale", 1.25f, 0.75f, 2.0f, -1);
    DataVarInt(this, &values.chance_to_die_when_hit_by_tak, "chance_to_die_when_hit_by_tak", 90, 0, 100, -1);
}

const char* WheelSurfaceRecord::GetTypeName() { return "WhlSurf"; }

int WheelSurfaceRecord::GetVersion() { return 1; }

const char* WheelParticleRecord::GetTypeName() { return "WhlPart"; }

int WheelParticleRecord::GetVersion() { return 1; }

// Finds the surface under a wheel; -1 while the wheel is in the air. Without ground the last one is kept.
extern "C" void Wheel__UpdateMaterial(Wheel* wheel) {
    if (wheel->ground) wheel->material = wheel->ground->GetSurfaceType(wheel->hitPos, -wheel->hitNormal, wheel->hitPart);
    if (wheel->state & 8) wheel->material = -1;
}

// Slots 3 (Load) and 7 (GetCell) of the editor side of the tyre tables.
extern "C" int WheelParticleTable__Load(RecordTable<U16>* self, char* name) { return WheelParticleGrid__Load(self, name); }

// The cells of this table have two bytes each.
extern "C" S16* WheelParticleTable__GetCell(RecordTable<WheelParticle>* self, int row, int column) {
    return (S16*)(void*)self->cells + (row * self->columnCount + column);
}

extern "C" int WheelSurfaceTable__Load(RecordTable<WheelSurface>* self, char* name) { return WheelSurfaceGrid__Load(self, name); }

extern "C" WheelSurface* WheelSurfaceTable__GetCell(RecordTable<WheelSurface>* self, int row, int column) {
    return &self->cells[row * self->columnCount + column];
}

void RiverRunWoodyVars::HandleEvent(int id, void* data, CActor* sender) {}

int RiverRunWoodyVars::GetDataSize() { return sizeof(values); }

#ifndef WHOLE_UNIT
extern "C" void TrampolineTargetVars__HandleEvent(TrampolineTargetVars* self, int id, void* data, CActor* sender) {}

extern "C" int TrampolineTargetVars__GetDataSize(TrampolineTargetVars* self) { return sizeof(self->values); }

extern "C" int TrampolineVars__GetDataSize(TrampolineVars* self) { return sizeof(self->values); }
#endif

void NapalmBlobVars::HandleEvent(int id, void* data, CActor* sender) {}

int NapalmBlobVars::GetDataSize() { return sizeof(values); }
