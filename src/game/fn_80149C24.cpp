#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" F32 lbl_803634C0[];
extern "C" char* fn_802B7EE4(char*);
extern "C" char* fn_802B8654(char*);
extern "C" void fn_802B7464(char*);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801CA81C(char*, int, int, char*, char*);
extern "C" void fn_80149C24(char* p) { char* g = PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0x11c), 0x27c), 0x80); if (!PORT_F(GP(char), g, 0x90)) PORT_F(GP(char), g, 0x90) = fn_802B8654(fn_802B7EE4(p)); char* o = PORT_F(GP(char), p, 0); if (PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), o, 0x80), 0xf0), 0xa) != 0x3402) return; fn_801187FC(o, 0x3401, 1, 0, 0, 1); char* e = PORT_F(GP(char), g, 0x90); if (e) { PORT_F(F32, e, 0x24) = lbl_803634C0[0]; fn_802B7464(e); } fn_801CA81C(lbl_803D5340, 0x2000d, 0, PORT_F(GP(char), p, 0), PORT_F(GP(char), PORT_F(GP(char), p, 0x11c), 0x27c)); }
