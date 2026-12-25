#include "port/types.h"
extern "C" {
void AvatarCheckCamNoY(int, int);
}
extern "C" void ScriptThunk_AvatarCheckCamNoY(int a, int b, int c) { AvatarCheckCamNoY(c, b); }
