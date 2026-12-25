#include "port/types.h"
extern "C" {
void MoveSheepToTarget(int);
}
extern "C" void ScriptThunk_MoveSheepToTarget(int a, int b, int c) { MoveSheepToTarget(c); }
