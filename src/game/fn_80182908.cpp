#include "port/types.h"
extern "C" {
void SetZVel(int);
}
extern "C" void ScriptThunk_SetZVel(int a, int b, int c) { SetZVel(c); }
