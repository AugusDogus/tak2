#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(S32*); };
extern "C" int fn_8010F4E0(char* p) { S32 r; PORT_F(GP(V), p, 0x3e8)->F(&r); return r; }
