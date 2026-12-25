#include "port/types.h"
extern "C" {
void BoardJumpLaunch(int);
}
extern "C" void ScriptThunk_BoardJumpLaunch(int a, int b, int c) { BoardJumpLaunch(c); }
