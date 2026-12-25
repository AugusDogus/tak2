#include "port/types.h"
extern "C" {
void LedgeGravity(int);
}
extern "C" void ScriptThunk_LedgeGravity(int a, int b, int c) { LedgeGravity(c); }
