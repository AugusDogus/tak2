#include "port/types.h"
extern "C" GP(char) gTimer;
extern "C" int EffectHandle__Release(char*);
extern "C" void Timer__Destroy(void) { char* o = gTimer; if (o) { GP(char)* h = (GP(char)*)(o + 0x30); int n = 2; do { EffectHandle__Release(*h++); } while (--n); delete o; gTimer = 0; } }
