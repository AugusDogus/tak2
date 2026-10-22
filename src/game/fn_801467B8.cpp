#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x100=1,a1+0xfc=0x15,a1+0x280=1,a1+0=0x81000000,0x810000a0=0x82000000
// ppcdiff-run: PPC_POKE=a1+0x100=1,a1+0xfc=0x15,a1+0x280=1,a1+0=0x81000000,0x810000a0=0
// ppcdiff-run: PPC_POKE=a1+0x100=0,a1+0x280=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" char lbl_8034BA74[];
extern "C" F32 lbl_80363278[];
extern "C" void fn_802AF10C(char*, GP(char)*, char*);
extern "C" void fn_802AD470(char*, float);
extern "C" void fn_80239D48(char*);
extern "C" void fn_80146D00(char*, int);
extern "C" void fn_8010F520(char*, int);
extern "C" void fn_801467B8(char* p) { char* m = p + 8; if (!PORT_F(S32, m, 0xf8)) PORT_F(S32, m, 0xf4) = 0; if (PORT_F(S32, m, 0xf4) == 0x15 && PORT_F(S32, p, 0x280)) { GP(char) h; fn_802AF10C(PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xc), &h, lbl_8034BA74); fn_802AD470(h, lbl_80363278[0]); if (PORT_F(GP(char), PORT_F(GP(char), p, 0), 0xa0)) fn_80239D48(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0xa0)); } fn_80146D00(p + 8, 0xe); fn_8010F520(PORT_F(GP(char), p, 0), 0); PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; PORT_F(S32, p, 0x280) = -1; PORT_F(S32, p, 0x27c) = 0; }
