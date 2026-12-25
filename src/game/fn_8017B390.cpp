#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };

extern "C" void fn_8017AFB4(char*);
extern "C" void fn_8017B390(char* p, int id) { if (id == 0x1002c && PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x538)) { V* v = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0); S32 z = 0; v->F(&z); fn_8017AFB4(p); } }
// ppcdiff-run: PPC_ARGS=a2=0x1002c
