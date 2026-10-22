#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(int); };
extern "C" int fn_800DC4AC(char*);
extern "C" void fn_80166D60(char* p) { int r = fn_800DC4AC(p + 8); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3f0)->F(r); }
