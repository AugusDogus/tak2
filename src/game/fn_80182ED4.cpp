#include "port/types.h"
extern "C" {
void AvatarShowParticleEffect(int, int);
}
extern "C" void ScriptThunk_AvatarShowParticleEffect(int a, int b, int c) { AvatarShowParticleEffect(c, b); }
