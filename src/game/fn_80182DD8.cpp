#include "port/types.h"
extern "C" {
void OffsetActor(int, int);
}
extern "C" void ScriptThunk_OffsetActor(int a, int b, int c) { OffsetActor(c, b); }
