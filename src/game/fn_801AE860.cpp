#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xe8]; virtual void F(int); };
extern "C" void fn_801AE860(char* p) { GP(V)* a = (GP(V)*)(p + 8); int z = 0; int n = 4; do { V* o = *a; if (o) { o->F(3); *a = (V*)z; } a++; } while (--n); }
