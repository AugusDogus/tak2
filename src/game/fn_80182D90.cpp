#include "port/types.h"
extern "C" {
void PlayIdleVoiceOver(int);
}
extern "C" void ScriptThunk_PlayIdleVoiceOver(int a, int b, int c) { PlayIdleVoiceOver(c); }
