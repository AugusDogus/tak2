#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS6(a) virtual void F(); };
extern "C" void fn_8010F520(char*, int);
extern "C" void fn_80151DA8(char* p) { PORT_F(GP(V), p, 8)->F(); fn_8010F520(PORT_F(GP(char), p, 0), 0); }
