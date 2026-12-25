#include "port/types.h"
extern "C" {
void AvatarOnSurface(int, int);
}
extern "C" void ScriptThunk_AvatarOnSurface(int a, int b, int c) { AvatarOnSurface(c, b); }
