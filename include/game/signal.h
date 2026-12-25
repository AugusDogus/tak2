#ifndef GAME_SIGNAL_H
#define GAME_SIGNAL_H
// Waves over time, for water, distortions and screen ripples. In the unit actor_scripts the copy of WaterSignal::Init lies between those
// of SpatialNode::Collect (game/collision.h) and the destructor of CQueryLine (game/query.h), so the original defined it between them.
#include "port/types.h"
#include "game/check.h"

// WaterSignal::type (the names are the values of the setting "Type")
enum WaterSignalType {
    kWaterSignal_None = 0,
    kWaterSignal_Sin = 1,
    kWaterSignal_Cos = 2,
    kWaterSignal_Noise = 3,
    kWaterSignal_FastNoise = 4,          // nearest entry of the table
    kWaterSignal_FastSmoothNoise = 5     // interpolated
};

// One period of noise, -1..1 (name descriptive).
struct NoiseTable {
    F32* values;
    F32 last;                    // index of the last value
    NoiseTable() { values = 0; }
    ~NoiseTable();               // 0x802EA61C
};
SIZE_CHECK(NoiseTable, 0x08);

extern "C" void NoiseTable__Fill(NoiseTable* self, float period, int count);

// Wave over time (name from the settings xSignal, ySignal, uSignal and vSignal).
struct WaterSignal {
    S32 type;                    // WaterSignalType
    F32 freq;
    F32 amp;
    NoiseTable noise;            // 0x0C

    WaterSignal() { type = kWaterSignal_None; }
    WaterSignal(int type, float freq, float amp) { Init(type, freq, amp); }
    // Without frequency or amplitude it is no signal. The noise table is made for the last two kinds.
    void Init(int type, float freq, float amp)
    {
        if (freq == 0.0f || amp == 0.0f) type = kWaterSignal_None;
        this->amp = amp;
        this->type = type;
        this->freq = freq;
        if (type == kWaterSignal_FastNoise || type == kWaterSignal_FastSmoothNoise) NoiseTable__Fill(&noise, freq, 128);
    }
    int IsOn() const { return type != 0; }
};
SIZE_CHECK(WaterSignal, 0x14);
OFFSET_CHECK(WaterSignal, noise, 0x0C);

#endif
