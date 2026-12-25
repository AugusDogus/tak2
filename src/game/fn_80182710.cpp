#include "port/types.h"
extern "C" {
void SheepIsOn(int);
}
extern "C" void ScriptThunk_SheepIsOn(int a, int b, int c) { SheepIsOn(c); }
