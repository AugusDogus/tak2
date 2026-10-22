#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" int fn_80129FD4(char* p) { PORT_F(GP(V), p, 8)->F(); char* o = PORT_F(GP(char), p, 0x538); PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x28) = o; if (o) PORT_F(U32, o, 0x10c) |= 0x10000; return PORT_F(S32, p, 8); }
