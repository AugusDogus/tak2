#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" char lbl_803D5340[];
extern "C" void fn_801C0BFC(const char*, char*, int);
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" void fn_800E7C10(char* p) { char* pl = ((PGlobals*)lbl_80404F64)->Get(PORT_F(U32, p, 0x2adc)); fn_801C0BFC("eject_drvr", p + 0x34, 0); fn_801CA6EC(lbl_803D5340, 0x1002c, 0, p, pl ? pl + 0x194 : 0); }
