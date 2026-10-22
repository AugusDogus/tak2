#include "port/types.h"
#include "game/vtab.h"
struct Sb { virtual int Go(); };
struct W { S32 a; GP(Sb) p; };
static inline int Run(W w) { return w.p->Go(); }
extern "C" int fn_8023DEF8(W* w) { return Run(*w); }
