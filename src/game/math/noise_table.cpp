// NoiseTable: one period of noise for the signals of the water surfaces.
#include "game/functions.h"
#include "game/water.h"

NoiseTable::~NoiseTable()
{
    if (values) MemFree(values);
}

// Fills the table with `count` values of tileable noise with this period, scaled to -1..1.
extern "C" void NoiseTable__Fill(NoiseTable* self, float period, int count)
{
    char noise[0x3838];     // state of the noise generator
    if (self->values) MemFree(self->values);
    self->values = (F32*)MemAlloc(count * sizeof(F32), 8);
    PerlinNoise__Construct((PerlinNoise*)noise);
    self->last = count - 1;
    float step = period / self->last;
    float x = 0.0f;
    float highest = -1.0f;
    float lowest = 1.0f;
    int i;
    for (i = 0; i < count; i++) {
        self->values[i] = PerlinNoise__TileableNoise1((const PerlinNoise*)noise, x, period);
        if (self->values[i] > highest) highest = self->values[i];
        if (self->values[i] < lowest) lowest = self->values[i];
        x += step;
    }
    float range = highest - lowest;
    float middle = range * 0.5f + lowest;
    float scale = 2.0f / range;
    for (i = 0; i < count; i++) self->values[i] = (self->values[i] - middle) * scale;
}
