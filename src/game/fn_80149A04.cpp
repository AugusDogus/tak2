#include "port/types.h"
struct A0 { char pad[0x190]; };
struct B { S32 x; };
struct D : A0, B { };
extern "C" B* fn_80149A04(char* p) { char* q = PORT_F(GP(char), p, 0); D* r = PORT_F(GP(D), q, 0x64d8); if (r) return r; r = PORT_F(GP(D), q, 0x64dc); if (r) return r; return 0; }
