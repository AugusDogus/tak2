#include "port/types.h"
struct E { S32 a, b; };
extern "C" void fn_801AB17C(E* e) { for (int i = 0; i < 19; i++) e[i].a = e[i].b; }
