#include "port/types.h"
extern "C" {
void DebugSignal(int);
}
extern "C" void ScriptThunk_DebugSignal(int a, int b, int c) { DebugSignal(c); }
