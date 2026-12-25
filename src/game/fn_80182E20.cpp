#include "port/types.h"
extern "C" {
void AvatarTriggerEvent(int, int);
}
extern "C" void ScriptThunk_AvatarTriggerEvent(int a, int b, int c) { AvatarTriggerEvent(c, b); }
