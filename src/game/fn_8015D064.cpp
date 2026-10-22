#include "port/types.h"
extern "C" void fn_80131DD0(char*);
extern "C" char* fn_8010F250(char*);
extern "C" int fn_800543DC(char*, int, int);
extern "C" void fn_8015CA54(char*);
extern "C" void fn_8015D064(char* p) { if (PORT_F(S32, p, 0x1c4) < 0) PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x2800) = PORT_F(F32, p, 0x1b8); else PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x2800) = PORT_F(F32, p, 0x1b4) * PORT_F(F32, p, 0x1b0); fn_80131DD0(PORT_F(GP(char), p, 0xf0)); if (fn_800543DC(fn_8010F250(PORT_F(GP(char), p, 0)), 7, 1)) fn_8015CA54(p); }
