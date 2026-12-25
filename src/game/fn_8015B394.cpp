#include "port/types.h"
extern "C" char lbl_803D613C[];
extern "C" char lbl_803D5340[];
extern "C" F32 lbl_80364A58[];
extern "C" GP(char) lbl_80404EDC;
extern "C" void fn_8008D7F0(char*, char*);
extern "C" void fn_801CA6EC(char*, int, int, int, int);
extern "C" void fn_8005559C(char*, int, float, int);
extern "C" void fn_8015B394(char* p) { char* q = PORT_F(GP(char), p, 0x120); if (q) { PORT_F(S32, p, 0x120) = 0; fn_8008D7F0(q, lbl_803D613C); } fn_801CA6EC(lbl_803D5340, 0x800fc, 0, 0, 0); fn_8005559C(lbl_80404EDC + 0x516c, 0, lbl_80364A58[0], 0); char* t = PORT_F(GP(char), p, 0) + 0x22c; PORT_F(F32, t, 0x20) = PORT_F(F32, t, 0xc); char* o = PORT_F(GP(char), p, 0); PORT_F(GP(char), o, 0x25c) = o + 0x234; }
