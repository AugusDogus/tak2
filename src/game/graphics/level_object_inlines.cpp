// Inline functions of the level objects and of the tire tracks that the original defines behind the code that calls them, so that the calls
// stay calls.
#include "game/functions.h"
#include "game/effect.h"
#include "game/light.h"

// Inline functions of several effects that the original defines behind the code that calls them, so that the calls stay calls: the level
// objects, tire tracks, the place and alpha of ground shadows, the place and axis of moving light glows, and the tuning table of the
// sprite effects on water.
#include "game/functions.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/light.h"
#include "game/model.h"
#include "game/variables.h"
#include "game/water.h"
#include "math/geom.h"

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
inline float LensFlare::Dropped1() { return (float)(int)(U16)rand() * (1.0f / 65535.0f); }
inline void LensFlare::Dropped2() { lastCamera.Zero(); }
inline void LensFlare::Dropped3() { lastTime = 0.0f; }
inline float LensFlare::Dropped4(int byte) { return (float)byte * (1.0f / 255.0f); }

extern "C" {
inline float Clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// Writes a pair of points of a tire track, the vertices index and index + 1. length: distance from the last full pair.
inline void TireTrackEffect__SetPair(TireTrackEffect* self, int index, Vec3f* left, Vec3f* right, float length)
{
    VertexBufferRef__BeginWrite(&self->vertices);
    self->vertices.SetColor(index, self->color);
    self->vertices.SetColor(index + 1, self->color);
    self->vertices.SetPos(index, *left);
    self->vertices.SetPos(index + 1, *right);
    Vec2f a, b;
    a.x = 1.0f;
    b.x = 0.0f;
    a.y = length * TireTrackEffect::invSegmentLength * kTireTrackPairStep + TireTrackEffect::pairV[index >> 1];
    b.y = a.x;
    self->vertices.SetTexCoord(index, a);
    self->vertices.SetTexCoord(index + 1, b);
    VertexBufferRef__Flush(&self->vertices);
}
}

