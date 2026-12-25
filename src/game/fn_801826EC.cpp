#include "port/types.h"
extern "C" {
void MoveSheepFromTarget(int);
}
extern "C" void ScriptThunk_MoveSheepFromTarget(int a, int b, int c) { MoveSheepFromTarget(c); }
