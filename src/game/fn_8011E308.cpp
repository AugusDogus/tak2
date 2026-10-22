#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x48]; VS1(a) virtual void F(); };
extern "C" V* fn_800863A8(char*, int);
extern "C" void fn_80084C18(V*);
extern "C" void fn_8011E308(char* p) { V* q = fn_800863A8(p + 0x50, 1); if (q) { PORT_F(GP(V), q, 0)->F(); fn_80084C18(q); } }
