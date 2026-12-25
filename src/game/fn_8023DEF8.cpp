#include "port/types.h"
#include "game/vtab.h"
struct Sb { virtual int Go(void* key, void* list); };
struct W { S32 a; GP(Sb) p; };
// Forwards the key to the owner's first virtual, together with this list.
extern "C" int fn_8023DEF8(W* w, void* key) { return w->p->Go(key, w); }
