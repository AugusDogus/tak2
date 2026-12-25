#include "port/types.h"
extern "C" {
void SetCamTarget(int, int);
}
extern "C" void ScriptThunk_SetCamTarget(int a, int b, int c) { SetCamTarget(c, b); }
