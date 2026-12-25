#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" char* CAvatar_GetMount(char*);
extern "C" void fn_80155DCC(char*);
extern "C" void fn_801561F8(char* p, int id) { if (id == 0x1002c && CAvatar_GetMount(PORT_F(GP(char), p, 0xf0))) { V* v = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0); S32 z = 0; v->F(&z); fn_80155DCC(p); } }
