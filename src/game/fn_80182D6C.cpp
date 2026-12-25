#include "port/types.h"
extern "C" {
void ShowSnowboard(int, int);
}
extern "C" void ScriptThunk_ShowSnowboard(int a, int b, int c) { ShowSnowboard(c, b); }
