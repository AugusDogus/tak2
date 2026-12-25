#include "port/types.h"
extern "C" {
void AvatarSay(int, int);
}
extern "C" void ScriptThunk_AvatarSay(int a, int b, int c) { AvatarSay(c, b); }
