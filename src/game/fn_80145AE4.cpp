#include "port/types.h"
extern "C" F32 lbl_80363230[];
extern "C" char lbl_80358854[];
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_802B01AC(char*, float);
extern "C" void fn_8010F194(char*, char*);
extern "C" int fn_8010F1A8(char*, int);
extern "C" int fn_801C0BA4(char*, char*, int);
extern "C" int fn_80145AE4(char* p) { int r = 0; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0xc00, 0, 0, 0, 1); fn_802B01AC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80) + 0x108, lbl_80363230[0]); fn_8010F194(PORT_F(GP(char), p, 0), p + 0x10); if (PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 0xc), 0x7c), 0x60c) && fn_8010F1A8(PORT_F(GP(char), p, 0), 0)) r = 1; PORT_F(S32, p, 8) = r; PORT_F(S32, p, 0x168) = 0; PORT_F(S32, p, 0x16c) = 1; PORT_F(U32, PORT_F(GP(char), p, 0), 0x1dc) &= ~4; fn_801C0BA4(lbl_80358854, PORT_F(GP(char), p, 0), 0); }
