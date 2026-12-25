#include "port/types.h"
extern "C" {
void SheepIsOff(int);
}
extern "C" void ScriptThunk_SheepIsOff(int a, int b, int c) { SheepIsOff(c); }
