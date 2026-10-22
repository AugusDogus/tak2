#include "port/types.h"
extern "C" char lbl_8034BA74[];
extern "C" F32 lbl_803633F4[];
extern "C" S32 lbl_80405BEC;
extern "C" void fn_80149C24(char*);
extern "C" void fn_802AF10C(char*, S32*, char*);
extern "C" void fn_802AD470(int, float);
extern "C" void fn_80239D48(char*);
extern "C" void fn_801478A8(char* p) { switch (PORT_F(S32, p, 0xf4)) { case 13: fn_80149C24(p); break; case 21: { S32 h; fn_802AF10C(PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xc), &h, lbl_8034BA74); fn_802AD470(h, lbl_803633F4[0]); char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0xa0); if (q) fn_80239D48(q); } break; } PORT_F(S32, PORT_F(GP(char), p, 0), 0x14) = lbl_80405BEC; }
