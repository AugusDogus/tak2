// Evaluation of a KeyCurve: a value over time, with a cubic Bezier segment between each two keys.
#include "game/functions.h"
#include "game/path.h"

// The curve is sampled at 10 places of a segment, u = 0, 1/9 .. 1.
#define kSampleStep (1.0f / 9.0f)

// Weights of the four points of a cubic Bezier segment.
static inline float Triple(float a) { return a * 3.0f; }
static inline float Weight0(float u) { float w = 1.0f - u; return w * w * w; }
static inline float Weight1(float u) { float w = 1.0f - u; return w * w * Triple(u); }
static inline float Weight2(float u) { float w = 1.0f - u; return w * Triple(u * u); }
static inline float Weight3(float u) { return u * u * u; }
static inline float Bezier(float u, float p0, float p1, float p2, float p3)
{
    return Weight0(u) * p0 + Weight1(u) * p1 + Weight2(u) * p2 + Weight3(u) * p3;
}

// Starts reading a curve.
extern "C" void KeyCurveReader__Start(KeyCurveReader* reader, KeyCurve* curve)
{
    reader->curve = curve;
    reader->key = curve->keys;
    reader->timesValid = 0;
}

// Value of the curve at a time; before the first and after the last key it is the value of that key. The second argument, the
// name of the channel, is not used.
// Within a segment the time is a Bezier function too: it is inverted with a table of 10 samples and linear interpolation.
extern "C" float KeyCurveReader__Evaluate(KeyCurveReader* reader, const char*, float time)
{
    KeyCurve* curve = reader->curve;
    if (time <= curve->startTime) return curve->keys[0].value;
    if (time >= curve->endTime) {
        KeyCurveKey* last = &curve->keys[curve->lastKey];
        return last->value;
    }
    // Back to the first key if the time went backwards.
    if (time < reader->key->time) {
        reader->key = curve->keys;
        reader->timesValid = 0;
    }
    while (time > reader->NextKey()->time) {
        reader->key++;
        reader->timesValid = 0;
    }
    if (!reader->timesValid) {
        float step = kSampleStep;
        float u = step;
        reader->times[0] = reader->key->time;
        reader->times[9] = reader->key[1].time;
        for (int i = 1; i < 9; i++) {
            KeyCurveKey* key = reader->key;
            reader->times[i] = Bezier(u, key->time, key->time1, key->time2, key[1].time);
            u += kSampleStep;
        }
        reader->timesValid = 1;
        reader->timeIndex = 0;
    }
    while (time > reader->times[reader->timeIndex + 1]) reader->timeIndex++;
    int i = reader->timeIndex;
    float part = (time - reader->times[i]) / (reader->times[i + 1] - reader->times[i]);
    float u = (float)i * kSampleStep + part * kSampleStep;
    KeyCurveKey* key = reader->key;
    return Bezier(u, key->value, key->value1, key->value2, key[1].value);
}
