#include "port/types.h"
extern "C" {
void TestFootprint(int);
}
extern "C" void ScriptThunk_TestFootprint(int a, int b, int c) { TestFootprint(c); }
