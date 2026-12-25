// A pool of oscillators: values that swing around a base, fade and end on their own. Nothing in the game takes one from the pool.
#define OWNS_80284100
#include "game/functions.h"
#include "game/check.h"
#include "game/list.h"

// Oscillator::flags
enum {
    kOscillatorActive = 0x1,
    kOscillatorSine = 0x2,          // adds the sine wave to the base
    kOscillatorAmplitude = 0x4,     // the amplitude changes, until it is 0
    kOscillatorFade = 0x8,          // the base changes, until it is 0
    kOscillatorFadeAtEnd = 0x10,    // fades after its duration instead of ending at once
    kOscillatorFaded = 0x20         // ends when its value is 0
};

struct Oscillator {
    U8 type;                        // 8 when the pool is set up
    U8 unk_01;
    U16 flags;
    S32 unk_04;
    F32 value;                      // 0x08: the result, not below 0
    F32 base;                       // 0x0C
    F32 baseSpeed;                  // 0x10: per second, like the other speeds
    F32 phase;                      // 0x14: radians
    F32 phaseSpeed;                 // 0x18
    F32 amplitude;                  // 0x1C
    F32 amplitudeSpeed;             // 0x20
    F32 duration;                   // 0x24: seconds left, 0 for no limit
    GP(Oscillator) next;            // 0x28
};
SIZE_CHECK(Oscillator, 0x2C);

struct OscillatorPool {
    SList free;
    SList used;                     // 0x0C
    GP(Oscillator) records;         // 0x18
    GP(GP(Oscillator)) updating;    // 0x1C: the used ones at the start of an update
    S32 updateCount;                // 0x20

    Oscillator* FirstUsed() const { return (Oscillator*)used.head; }
};
SIZE_CHECK(OscillatorPool, 0x24);

extern "C" {
extern OscillatorPool lbl_803D6E88;
extern F32 gSecPerTick;

void Oscillator__Free(Oscillator* self);
void Oscillator__Evaluate(Oscillator* self);

int OscillatorPool__Initialize(int count)
{
    memset(&lbl_803D6E88, 0, sizeof(OscillatorPool));
    if (!count) return 1;
    OscillatorPool* pool = &lbl_803D6E88;
    pool->records = (Oscillator*)MemAlloc(count * sizeof(Oscillator), 8);
    SList__Init(&pool->free, 0x28);
    SList__LinkArray(&pool->free, pool->records, count, sizeof(Oscillator));
    SList__Init(&pool->used, 0x28);
    pool->updating = (GP(Oscillator)*)MemAlloc(count * sizeof(Oscillator*), 8);
    Oscillator* o = pool->records;
    for (int i = 0; i < count; i++, o++) {
        o->type = 8;
        o->unk_01 = 0;
        o->flags = 0;
    }
    return 1;
}

// Gives an oscillator back to the pool.
void Oscillator__Free(Oscillator* self)
{
    SList__Remove(&lbl_803D6E88.used, self);
    SList__PushFront(&lbl_803D6E88.free, self);
    self->flags = 0;
}

// Updates all oscillators by one frame. gSecPerTick is the length of the frame here.
void OscillatorPool__Update()
{
    Oscillator* o;
    if (!lbl_803D6E88.FirstUsed()) return;
    lbl_803D6E88.updateCount = 0;
    for (o = lbl_803D6E88.FirstUsed(); o; o = o->next) {
        lbl_803D6E88.updating[lbl_803D6E88.updateCount++] = o;
        o->flags |= kOscillatorActive;
    }
    for (int i = 0; i < lbl_803D6E88.updateCount; i++) {
        o = lbl_803D6E88.updating[i];
        if ((o->flags & kOscillatorActive) == 0) continue;
        int ended = 0;
        if (o->flags & kOscillatorSine) o->phase += o->phaseSpeed * gSecPerTick;
        if (o->flags & kOscillatorFade) {
            o->base += o->baseSpeed * gSecPerTick;
            if (o->base <= 0.0f) o->flags |= kOscillatorFaded;
        }
        if (o->flags & kOscillatorAmplitude) {
            o->amplitude += o->amplitudeSpeed * gSecPerTick;
            if (o->amplitude <= 0.0f) o->flags &= ~kOscillatorAmplitude;
        }
        if (o->duration != 0.0f) {
            o->duration -= gSecPerTick;
            if (o->duration <= 0.0f) {
                o->duration = 0.0f;
                if ((o->flags & kOscillatorFadeAtEnd) && o->baseSpeed != 0.0f) o->flags |= kOscillatorFade;
                else ended = 1;
            }
        }
        Oscillator__Evaluate(o);
        if (o->value <= 0.0f && (o->flags & kOscillatorFaded)) ended = 1;
        if (ended) Oscillator__Free(o);
    }
}

void Oscillator__Evaluate(Oscillator* self)
{
    self->value = self->base;
    if (self->flags & kOscillatorSine) self->value += self->amplitude * sinf(self->phase);
    if (self->value < 0.0f) self->value = 0.0f;
}

}
