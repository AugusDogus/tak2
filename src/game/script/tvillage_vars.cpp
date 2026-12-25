// Tuning tables of the two kinds of enemies behind the TVillage scripts, Pinz and Needlz, and the inline functions of the headers that
// the compiler placed at the end of the unit of the script natives.
#define OWNS_8002BAB0
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/variables.h"

// Wave that shifts the rings of a distortion along its axis.
struct DistortionWave {
    enum Kind { kNone = 0, kSine = 1, kCosine = 2, kNoise = 3, kTable = 4, kSmoothTable = 5 };

    S32 kind;
    F32 frequency;
    F32 amplitude;
    GP(F32) table;                  // for the last two kinds
    F32 tableMax;
};
SIZE_CHECK(DistortionWave, 0x14);

extern "C" {
void BindFloat(TuningTable* table, F32* value, const char* name, float initial, float min, float max, int event)
    asm("CTuningSet__BindFloat");
void BindInt(TuningTable* table, S32* value, const char* name, int initial, int min, int max, int event) asm("DataVarInt");
void TuningTable_dtor(TuningTable* self, int flags) asm("TuningTable__Destroy");

// Construction of the static objects of the unit; there is nothing to construct.
void ScriptNatives__StaticInit(int initialize, unsigned int priority) {}

// Adds the entities of this node and the nodes below it whose rectangles overlap r.
void SpatialTree__CollectEntriesOverlappingBounds(SpatialNode* node, Array<GP(CStageEntity)>* out, RectXZ* r) {
    node->Query(out, r);
}

// Sets up a wave; without frequency or amplitude it is none. The noise table is made for the last two kinds.
void DistortionWave__Init(DistortionWave* wave, int kind, float frequency, float amplitude) {
    if (frequency == 0.0f || amplitude == 0.0f) kind = DistortionWave::kNone;
    wave->amplitude = amplitude;
    wave->kind = kind;
    wave->frequency = frequency;
    if (kind == DistortionWave::kTable || kind == DistortionWave::kSmoothTable) NoiseTable__Fill(&wave->table, frequency, 128);
}
}

CQueryLine::~CQueryLine() {}

// The destructors of the two tables were made by the compiler and only pass on to the base.
extern "C" void PinzTVillageVars__dtor(PinzTVillageVars* self, int flags) { TuningTable_dtor(self, flags); }

void PinzTVillageVars::Register() {
    BindFloat(this, &values.RotateSpeed, "RotateSpeed", 0.1f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.GetAmmoRunSpeed, "GetAmmoRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AmmoPickupDistSquared, "AmmoPickupDistSquared", 0.4f, 0.0f, 20.0f, -1);
    BindInt(this, &values.AmmoRefuel, "AmmoRefuel", 1, 0, 10, -1);
    BindFloat(this, &values.AttackRunSpeed, "AttackRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AttackTimeout, "AttackTimeout", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AttackThrowDist, "AttackThrowDist", 4.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AttackThrowVel, "AttackThrowVel", 10.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.WeGotHitTimeout, "WeGotHitTimeout", 1.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.HeadSizeSpringK, "HeadSizeSpringK", 0.2f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.HeadSizeDampen, "HeadSizeDampen", -0.1f, 0.0f, 20.0f, -1);
    BindInt(this, &values.HitsUntilDeath, "HitsUntilDeath", 0, 0, 20, -1);
}

extern "C" void NeedlzTVillageVars__dtor(NeedlzTVillageVars* self, int flags) { TuningTable_dtor(self, flags); }

void NeedlzTVillageVars::Register() {
    BindFloat(this, &values.RotateSpeed, "RotateSpeed", 0.1f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.GetAmmoRunSpeed, "GetAmmoRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AmmoPickupDistSquared, "AmmoPickupDistSquared", 0.4f, 0.0f, 20.0f, -1);
    BindInt(this, &values.AmmoRefuel, "AmmoRefuel", 1, 0, 10, -1);
    BindFloat(this, &values.AttackRunSpeed, "AttackRunSpeed", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AttackTimeout, "AttackTimeout", 3.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AttackThrowDist, "AttackThrowDist", 4.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.AttackThrowVel, "AttackThrowVel", 10.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.WeGotHitTimeout, "WeGotHitTimeout", 1.0f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.HeadSizeSpringK, "HeadSizeSpringK", 0.2f, 0.0f, 20.0f, -1);
    BindFloat(this, &values.HeadSizeDampen, "HeadSizeDampen", -0.1f, 0.0f, 20.0f, -1);
    BindInt(this, &values.HitsUntilDeath, "HitsUntilDeath", 0, 0, 20, -1);
}

void NeedlzTVillageVars::HandleEvent(int id, void* data, CActor* sender) {}

int NeedlzTVillageVars::GetDataSize() { return sizeof(values); }

void PinzTVillageVars::HandleEvent(int id, void* data, CActor* sender) {}

int PinzTVillageVars::GetDataSize() { return sizeof(values); }

// Runs when the game starts.
extern "C" void ScriptNatives__GlobalCtor() {
    ScriptNatives__StaticInit(1, 0xFFFF);
}
