#include "port/types.h"
extern "C" char lbl_803D55F4[];
extern "C" char lbl_8035B298[];
extern "C" char lbl_8035B3BC[];
extern "C" void fn_801E1DFC(char*);
extern "C" void fn_801E1E00(char*, char*);
extern "C" int fn_801E1E04(char*, char*, char*);
extern "C" void fn_800AD504(char* p) { if (PORT_F(S32, p, 0x264)) { fn_801E1DFC(lbl_803D55F4); fn_801E1E00(lbl_803D55F4, lbl_8035B298); PORT_F(S32, p, 0x47c) = fn_801E1E04(lbl_803D55F4, lbl_8035B3BC, lbl_8035B3BC); } }
