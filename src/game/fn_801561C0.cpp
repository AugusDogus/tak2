#include "port/types.h"
struct A0 { char pad[0x190]; };
struct B { S32 x; };
struct D : A0, B { };
extern "C" D* fn_8012A244(char*);
extern "C" B* fn_801561C0(char* p) { return fn_8012A244(PORT_F(GP(char), p, 0xf0)); }
