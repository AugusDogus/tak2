#include "port/types.h"
extern "C" {
void RopeSwingState(int);
}
extern "C" void ScriptThunk_RopeSwingState(int a, int b, int c) { RopeSwingState(c); }
