#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5DCC[];
extern "C" void fn_80151604(char*);
extern "C" void fn_80131DD0(char*);
extern "C" void fn_801514A0(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x2828); if (o && (PORT_F(S32, o, 0) & lbl_803C5DCC[0].m) == lbl_803C5DCC[0].v) PORT_F(GP(char), p, 0x130) = o; else PORT_F(S32, p, 0x130) = 0; fn_80151604(p); fn_80131DD0(PORT_F(GP(char), p, 0xf0)); }
