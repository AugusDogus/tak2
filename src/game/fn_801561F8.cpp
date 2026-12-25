#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" char* fn_8012A244(char*);
extern "C" void fn_80155DCC(char*);
extern "C" void fn_801561F8(char* p, int id) { if (id == 0x1002c && fn_8012A244(PORT_F(GP(char), p, 0xf0))) { V* v = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0); S32 z = 0; v->F(&z); fn_80155DCC(p); } }
// ppcdiff-run: PPC_ARGS=a2=0x1002c
