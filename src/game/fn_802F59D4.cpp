#include "port/types.h"
extern "C" void LevelObjectList__FreeEntry(void* a, void* b);
struct O { GP(void) a; GP(void) b; };
extern "C" void fn_802F59D4(O* o) { if (o->b) { LevelObjectList__FreeEntry(o->a, o->b); o->b = 0; } }
