#include "port/types.h"
extern "C" {
void PlaySplatVoiceOver(int);
}
extern "C" void ScriptThunk_PlaySplatVoiceOver(int a, int b, int c) { PlaySplatVoiceOver(c); }
