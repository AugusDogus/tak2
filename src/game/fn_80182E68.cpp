#include "port/types.h"
extern "C" {
void TempAvatarPlaySfx(int, int);
}
extern "C" void ScriptThunk_TempAvatarPlaySfx(int a, int b, int c) { TempAvatarPlaySfx(c, b); }
