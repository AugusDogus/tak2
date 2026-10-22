#include "port/types.h"
#include "game/vtab.h"
struct V6 { F32 v[6]; };
struct V { char pad[4]; VS1(a) virtual void F(V6*); };
extern "C" F32 lbl_803640EC[];
extern "C" int fn_80151A98(char* p) { V6 v; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3ec)->F(&v); return v.v[0] >= lbl_803640EC[0]; }
