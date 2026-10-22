#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" void fn_80155DCC(char*);
extern "C" char* fn_8012A244(char*);
extern "C" char* fn_8021467C(char*, int);
extern "C" void fn_8010329C(char*);
extern "C" void fn_800FC350(char*);
extern "C" void fn_800557AC(char*);
extern "C" void fn_80155A4C(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0), 0x210) > 2) fn_80155DCC(p); PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; if (fn_8012A244(PORT_F(GP(char), p, 0xf0))) { char* q = fn_8012A244(PORT_F(GP(char), p, 0xf0)); PORT_F(S32, q, 0x374) = 0; PORT_F(S32, q, 0x28) = 0; PORT_F(S32, q, 0x378) = 0; } char* t = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bc4) + 0x70; char* r = fn_8021467C(t, 0xd); PORT_F(GP(char), r, 0x10) = PORT_F(GP(char), p, 0); fn_8010329C(r); fn_800FC350(fn_8021467C(t, 10)); fn_800557AC(lbl_80404EDC + 0x516c); }
