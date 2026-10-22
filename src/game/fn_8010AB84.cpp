#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" void fn_8010AB7C(V*);
extern "C" void fn_8010AB84(V* p, char* rec, int save) { if (save) { PORT_F(V3, rec, 0) = PORT_F(V3, p, 0x15c); PORT_F(F32, rec, 0xc) = PORT_F(F32, p, 0x168); } else { p->F(); PORT_F(V3, p, 0x15c) = PORT_F(V3, rec, 0); PORT_F(F32, p, 0x168) = PORT_F(F32, rec, 0xc); } fn_8010AB7C(p); }
