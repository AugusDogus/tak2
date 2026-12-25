#include "port/types.h"
extern "C" {
void JumpLaunch(int);
}
extern "C" void ScriptThunk_JumpLaunch(int a, int b, int c) { JumpLaunch(c); }
