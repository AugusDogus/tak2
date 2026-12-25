#include "port/types.h"
extern "C" void MemberFunctorCallback();
extern "C" int ts_RegisterNative(void*, int, int);
extern "C" int AvatarRegisterScriptMethod(int a, int b, int c) { ts_RegisterNative((void*)MemberFunctorCallback, c, b); }
