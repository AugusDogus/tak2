#include "port/types.h"
extern "C" F32 lbl_80360B20[];
extern "C" int fn_8013D230(char*);
extern "C" int fn_801271B4(char*);
static inline bool Busy(char* g) { bool r = false; if (PORT_F(S32, g, 0x8c) && PORT_F(S32, g, 0x90) <= 0) r = true; return r; }
extern "C" int fn_80125BBC(char* p) { char* g = PORT_F(GP(char), p, 0); if (PORT_F(S32, PORT_F(GP(char), g, 0x5bf8), 0x1b8)) return 0; if (PORT_F(F32, g, 0x114) != lbl_80360B20[0]) return 0; if (Busy(g)) return 0; char* h = PORT_F(GP(char), p, 0); int s = PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), h, 0x80), 0xf0), 0xa); if (PORT_F(S32, h, 0x32c) == 0xb && fn_8013D230(PORT_F(GP(char), h, 0x438)) == 1) return 0; switch (s) { case 0x901: fn_801271B4(p + 8); case 0xa01: case 0xb01: return 1; default: return fn_801271B4(p + 8); } }
