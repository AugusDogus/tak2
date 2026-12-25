#include "port/types.h"
extern "C" F32 lbl_803641A8[];
extern "C" F32 lbl_803D527C[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_802B01AC(char*, float);
extern "C" void fn_8010F194(char*, char*);
extern "C" void fn_80154514(char* p) { if (PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 8), 0xc), 0x504) < 0) CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x2501, 0, 0, 0, 1); else CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x2500, 0, 0, 0, 1); fn_802B01AC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80) + 0x108, lbl_803641A8[0]); fn_8010F194(PORT_F(GP(char), p, 0), p + 0xc); PORT_F(S32, p, 0x114) = 0; PORT_F(F32, p, 0x118) = lbl_803D527C[0]; }
