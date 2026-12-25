// The values of the fade curves; t is the time since the start in seconds.
#include "game/functions.h"
#include "game/sound.h"

// Retail has neither the constructor nor the function behind it: its linker dropped them, only their constants are left. The bodies are
// guesses.
SineCurve::SineCurve(float rate) { this->rate = rate; }

void SineCurve__Dropped(SineCurve* self) { self->start = 0.0f; }

float SineCurve::Evaluate(float t) { return sinf(rate * t); }

float FadeOutCurve::Evaluate(float t) { return 1.0f - ClampN(t / length, 0.0f, 1.0f); }

float FadeInCurve::Evaluate(float t) { return ClampN(t / length, 0.0f, 1.0f); }
