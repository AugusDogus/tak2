#include "port/types.h"
extern "C" {
void SlideParticle(int);
}
extern "C" void ScriptThunk_SlideParticle(int a, int b, int c) { SlideParticle(c); }
