#include "port/types.h"
struct N8 { S32 a, b; };
struct Lvl { S32 a; GP(char) name; char pad[0x2c]; };
extern "C" N8 lbl_80351DD0;
extern "C" Lvl lbl_80399440[];
extern "C" char lbl_8035EE38[];
extern "C" char lbl_8035EE00[];
extern "C" char lbl_8034B93C[];
extern "C" GP(char) lbl_80405780;
extern "C" char* fn_80066874(void);
extern "C" void fn_80190CB4(char*, const char*);
extern "C" int fn_800FC5E4(char*, char*);
extern "C" int fn_801CE3A8(char*, char*, int);
extern "C" void fn_800FC714(char* p) { char buf[256]; char* g = PORT_F(GP(char), fn_80066874(), 0x3a0); fn_80066874(); *(N8*)buf = lbl_80351DD0; fn_80190CB4(buf, lbl_80399440[PORT_F(S32, g, 4)].name); fn_80190CB4(buf, lbl_8035EE38); if (!fn_800FC5E4(p, buf)) fn_800FC5E4(p, lbl_8035EE00); PORT_F(S32, p, 0xb8) = fn_801CE3A8(lbl_80405780, lbl_8034B93C, -1); }
