#ifndef GAME_WATER_WAVES_H
#define GAME_WATER_WAVES_H
// What disturbs a water pool: things that float in it, and wave generators.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

// Something that floats in a pool and disturbs it (name descriptive).
struct WaterPoolFloater {
    F32 minRadius, maxRadius;    // rings of finer cells around it
    U8 rings;                    // 0x08
    S32 unk_0C;                  // 0, never read
    F32 weight;                  // 0x10
    F32 topSpeed;                // 0x14
    // the vtable pointer is here, at 0x18
    WaterPoolFloater() { unk_0C = 0; }
    virtual const Vec3f& GetPos() = 0;   // slot 0
    virtual void* GetShape() = 0;        // slot 1, oriented box
    virtual const Vec3f& GetVel() = 0;   // slot 2
    ~WaterPoolFloater() {}               // not virtual
};
SIZE_CHECK(WaterPoolFloater, 0x1C);
OFFSET_CHECK(WaterPoolFloater, weight, 0x10);

// Adds to the height of a pool for some time (name as in the recovered function names).
struct WaterWaveGenerator {
    char unk_00[0x1C];
    F32 timeLeft;                // 0x1C, 0: does not end
    F32 duration;                // 0x20
    S32 unk_24;
    // the vtable pointer is here, at 0x28
    virtual ~WaterWaveGenerator();                           // slot 0
    virtual int Step(float dt, float dx, float dz);          // slot 1, not 0 when it has ended
    virtual float GetHeight(float time, float x, float z) = 0;   // slot 2
    virtual void Empty();                                    // slot 3, no code calls it
};
SIZE_CHECK(WaterWaveGenerator, 0x2C);
OFFSET_CHECK(WaterWaveGenerator, timeLeft, 0x1C);

// Ring that grows around a point (name descriptive; no code of the game makes one).
struct WaterRingWave : WaterWaveGenerator {
    F32 x, z;                    // 0x2C
    F32 attack, sustain, release;// 0x34
    F32 growRate;                // 0x40
    S32 unk_44;
    F32 startPosition;           // 0x48
    F32 waveNumber;              // 0x4C
    F32 amp;                     // 0x50
    F32 length, invLength;       // 0x54

    virtual ~WaterRingWave();
    virtual int Step(float dt, float dx, float dz);
    virtual float GetHeight(float time, float x, float z);
    virtual void Empty();
};
SIZE_CHECK(WaterRingWave, 0x5C);
OFFSET_CHECK(WaterRingWave, attack, 0x34);
OFFSET_CHECK(WaterRingWave, amp, 0x50);

#endif
