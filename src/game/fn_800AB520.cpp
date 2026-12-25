#include "port/types.h"
extern "C" F32 lbl_8035B244[];
extern "C" void fn_800AB580(char*, int);
extern "C" void CActor_MarkForDeath(char*, float);
extern "C" void fn_800AB520(char* p) { fn_800AB580(p, 0); if ((PORT_F(U32, p, 0x538) & 2) && !PORT_F(S32, p, 0x528)) CActor_MarkForDeath(p, lbl_8035B244[0]); PORT_F(S32, p, 0x4f4) = 0; }
