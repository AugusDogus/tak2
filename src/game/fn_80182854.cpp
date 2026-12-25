#include "port/types.h"
extern "C" {
void RollParticle(int);
}
extern "C" void ScriptThunk_RollParticle(int a, int b, int c) { RollParticle(c); }
