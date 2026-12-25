#include "port/types.h"
extern "C" {
void Footprint(int);
}
extern "C" void ScriptThunk_Footprint(int a, int b, int c) { Footprint(c); }
