#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
struct W { char pad[4]; VS6(a) virtual void G(); };
extern "C" int fn_8012A15C(char*, int);
extern "C" int fn_8012A03C(char* p) { S32 z = 0; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3bc)->F(&z); PORT_F(GP(W), p, 8)->G(); return fn_8012A15C(p, 0); }
