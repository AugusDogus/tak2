#include "port/types.h"
extern "C" F32 lbl_803633F0[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80149B64(char*);
extern "C" void fn_80149C24(char*);
extern "C" void fn_801477F4(char* p, float a, float t) { switch (PORT_F(S32, p, 0xf4)) { case 10: { char* o = PORT_F(GP(char), p, 0); int s = PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), o, 0x80), 0xf0), 0xa); int id; if (s == 0x300) break; if (t > lbl_803633F0[0]) { if (s == 0x2001) break; id = 0x2001; } else { if (s != 0x2001) break; id = 0x2002; } CAvatar_StartAnimation(o, id, 1, 0, 0, 1); break; } case 13: if (t > lbl_803633F0[0]) fn_80149B64(p); else fn_80149C24(p); break; } }
