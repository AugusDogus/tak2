#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" void SetLedgeCriteriaGround(char* p) { V* o = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3bc); S32 one = 1; o->F(&one); }
