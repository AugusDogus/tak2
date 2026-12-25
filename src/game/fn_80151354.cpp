#include "port/types.h"
extern "C" U32 lbl_803C5DCC[];
extern "C" void fn_8010F194(char*, char*);
extern "C" int fn_8010F1A8(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80140B64(char*, char*);
extern "C" void fn_80140BC0(char*, char*);
extern "C" void fn_80151354(char* p) { fn_8010F194(PORT_F(GP(char), p, 0), p + 8); if (fn_8010F1A8(PORT_F(GP(char), p, 0), 4)) PORT_F(U32, p, 0x134) |= 0x80000000; else PORT_F(U32, p, 0x134) &= 0x7fffffff; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x100, 1, 1, 0, 1); char* q = PORT_F(GP(char), p, 0xf0); fn_80140B64(q + 0x128, q + 0x130); q = PORT_F(GP(char), p, 0xf0); fn_80140BC0(q + 0x128, q + 0x568); char* c = PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x2828); if (c && (PORT_F(U32, c, 0) & lbl_803C5DCC[1]) == lbl_803C5DCC[0]) PORT_F(GP(char), p, 0x130) = c; else PORT_F(S32, p, 0x130) = 0; }
