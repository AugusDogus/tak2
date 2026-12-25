#include "port/types.h"
extern "C" {
void HitTripWire(int);
}
extern "C" void ScriptThunk_HitTripWire(int a, int b, int c) { HitTripWire(c); }
