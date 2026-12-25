#include "port/types.h"
extern "C" {
void AvatarStopLoopSfx(int);
}
extern "C" void ScriptThunk_AvatarStopLoopSfx(int a, int b, int c) { AvatarStopLoopSfx(c); }
