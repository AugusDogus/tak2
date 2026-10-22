#include "port/types.h"
extern "C" F32 lbl_8035FF7C[];
extern "C" F32 lbl_8035FF80[];
extern "C" void fn_80115A54(char*, float);
extern "C" void fn_801198E4(char* p, int n) { PORT_F(S32, p, 0x6524) = n; if (n > 4) PORT_F(F32, p, 0x220) = lbl_8035FF7C[0]; else PORT_F(F32, p, 0x220) = lbl_8035FF80[0]; fn_80115A54(p, PORT_F(F32, p, 0x220)); }
