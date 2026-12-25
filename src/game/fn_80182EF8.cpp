#include "port/types.h"
extern "C" {
void AvatarAdjustHealth(int, int);
}
extern "C" void ScriptThunk_AvatarAdjustHealth(int a, int b, int c) { AvatarAdjustHealth(c, b); }
