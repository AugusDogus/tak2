#include "port/types.h"
extern "C" {
void VariableHeightJump(int, int);
}
extern "C" void ScriptThunk_VariableHeightJump(int a, int b, int c) { VariableHeightJump(c, b); }
