#include "port/types.h"
extern "C" {
void ClearTripTriggerFlag(int);
}
extern "C" void ScriptThunk_ClearTripTriggerFlag(int a, int b, int c) { ClearTripTriggerFlag(c); }
