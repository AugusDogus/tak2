#include "port/types.h"
struct Q { S32 a, b; };
struct L { S32 x; GP(char) name; char pad[0x2c]; };
extern "C" Q lbl_80351DD0[];
extern "C" L lbl_80399440[];
extern "C" const char lbl_8035F1F0[];
extern "C" char* fn_80066874(void);
extern "C" void fn_80190CB4(char*, const char*);
extern "C" void fn_802118E4(char*, char*);
extern "C" void fn_80101BD0(char* p) { char buf[0x100]; char* g = PORT_F(GP(char), fn_80066874(), 0x3a0); fn_80066874(); int lv = PORT_F(S32, g, 4); *(Q*)buf = lbl_80351DD0[0]; fn_80190CB4(buf, lbl_80399440[lv].name); fn_80190CB4(buf, lbl_8035F1F0); fn_802118E4(p, buf); }
