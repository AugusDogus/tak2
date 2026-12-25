#include "port/types.h"
extern "C" int strncasecmp(char* a, char* b, int n);
struct E { S32 a; GP(char) name; S32 c; };
struct O { char pad[0x12]; U16 cnt; GP(E) e; };
extern "C" E* AnimationData__FindTrack(O* o, char* key) { int i = 0; E* r = o->e; if (i < o->cnt) { E* q = r; do { if (strncasecmp(q->name, key, 0xf) == 0) { r = q; return r; } i++; q++; } while (i < o->cnt); } return 0; }
