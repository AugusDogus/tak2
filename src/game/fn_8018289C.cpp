#include "port/types.h"
extern "C" {
void LandParticle(int);
}
extern "C" void ScriptThunk_LandParticle(int a, int b, int c) { LandParticle(c); }
