#include "port/types.h"
struct A0 { char pad[0x190]; };
struct B { S32 x; };
struct D : A0, B { };
extern "C" D* CAvatar_GetMount(char*);
extern "C" B* fn_801561C0(char* p) { return CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)); }
