#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS7(a) virtual void F(); };
extern "C" int fn_8012A3F8(V*);
extern "C" char* fn_802A5D44(int);
extern "C" void fn_8012A43C(V*, int);
extern "C" void fn_8012A340(V*);
extern "C" void fn_8012A360(V* p, S32* rec, int save) { if (save) { char* o = PORT_F(GP(char), p, 0x538); if (o) rec[0] = PORT_F(S32, o, 0x108); rec[1] = fn_8012A3F8(p); } else { if (rec[0]) PORT_F(GP(char), p, 0x538) = fn_802A5D44(rec[0]); fn_8012A43C(p, rec[1]); p->F(); } fn_8012A340(p); }
