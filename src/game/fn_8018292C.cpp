#include "port/types.h"
extern "C" {
void SetYVel(int);
}
extern "C" void ScriptThunk_SetYVel(int a, int b, int c) { SetYVel(c); }
