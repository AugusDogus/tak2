#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x48]; VS1(a) virtual int F(); };
extern "C" V* fn_800863A8(char*, int);
extern "C" void fn_80084C54(V*);
extern "C" void fn_8011E288(char* p, int f) { V* q = fn_800863A8(p + 0x50, 1); if (!q) return; if (!PORT_F(GP(V), q, 0)->F() && !f) return; if (PORT_F(U16, PORT_F(GP(char), q, 0x30), 2) & 1) fn_80084C54(q); }
