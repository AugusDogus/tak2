#include "port/types.h"
extern "C" {
void SheepWearShrinkDave(int);
}
extern "C" void ScriptThunk_SheepWearShrinkDave(int a, int b, int c) { SheepWearShrinkDave(c); }
