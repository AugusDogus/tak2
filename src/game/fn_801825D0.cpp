#include "port/types.h"
extern "C" {
void RopeLaunch(int);
}
extern "C" void ScriptThunk_RopeLaunch(int a, int b, int c) { RopeLaunch(c); }
