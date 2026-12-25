#include "port/types.h"
extern "C" {
void SetAnimationRate(int, int);
}
extern "C" void ScriptThunk_SetAnimationRate(int a, int b, int c) { SetAnimationRate(c, b); }
