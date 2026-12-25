#include "port/types.h"
extern "C" char lbl_80363158[];
extern "C" int fn_801450CC(char*);
extern "C" int fn_801C0D14(char*);
extern "C" void SfxLoop_Stop(char*);
extern "C" int fn_801C0A78(char*, char*, char*, char*);
extern "C" void fn_80143200(char* p) { int v = fn_801450CC(p); if (v == PORT_F(S32, p, 0x60)) return; if (!fn_801C0D14(PORT_F(GP(char), p, 0xc8))) { char* h = p + 0xc8; SfxLoop_Stop(h); char* q = PORT_F(GP(char), p, 0); fn_801C0A78(lbl_80363158, q + 0x34, q + 0x64, h); } PORT_F(S32, p, 0x60) = v; }
