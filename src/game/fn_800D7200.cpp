#include "port/types.h"
extern "C" F32 lbl_8035D2FC[];
extern "C" void CActor_MarkForDeath(char*, float);
extern "C" void fn_800D7200(char* p) { int z = 0; for (int i = PORT_F(S32, p, 0x894) - 1; i >= 0; i--) { GP(char)* e = (GP(char)*)(p + 0x89c) + i; if (*e) { CActor_MarkForDeath(*e, lbl_8035D2FC[0]); *((GP(char)*)(p + 0x89c) + i) = (char*)0; PORT_F(S32, p, 0x894) = PORT_F(S32, p, 0x894) - 1; } } }
