#include "port/types.h"
extern "C" { int ts_RegisterNative(int b, int c, int d); }
extern "C" int AvatarRegisterScriptFunction(int a, int b, int c, int d) { ts_RegisterNative(b, c, d); }
