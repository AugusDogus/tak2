#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[4]; VS6(a) virtual void G(); };
extern "C" int fn_8012A15C(char*, int);
struct V { char pad[4]; virtual void F(S32*); };
struct O { char pad[0x3bc]; GP(V) prop; void Set(int x) { S32 v = x; prop->F(&v); } };
extern "C" int fn_8012A03C(char* p) { PORT_F(GP(O), p, 0)->Set(0); PORT_F(GP(W), p, 8)->G(); return fn_8012A15C(p, 0); }
