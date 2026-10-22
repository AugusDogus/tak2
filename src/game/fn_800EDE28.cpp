#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS1(a) virtual void F(); };
extern "C" GP(V) lbl_803A14E4[];
extern "C" S32 lbl_804050E8;
extern "C" void fn_800EDF50(char*);
extern "C" void fn_800EDE28(void) { for (int i = 0; i < 10; i++) { V* o = lbl_803A14E4[i]; if (o) { if (!lbl_804050E8) o->F(); else if (PORT_F(S32, o, 0)) o->F(); if (PORT_F(S32, o, 8)) fn_800EDF50(PORT_F(GP(char), o, 4)); } } }
