#include "port/types.h"
extern "C" F32 lbl_8035F788[];
extern "C" char lbl_80350034[];
extern "C" char lbl_8035F770[];
extern "C" char lbl_8035F780[];
extern "C" void fn_8010C2A0(char*);
extern "C" char* fn_8023B9F8(char*, char*);
extern "C" int fn_80286054(char*, char*, char*, float, float);
extern "C" void fn_8028741C(int, int);
extern "C" void fn_8010C1D0(char* p, int a, int b) { if (a) PORT_F(S32, p, 0x6104) = 0; if (b) { fn_8010C2A0(p); if (PORT_F(S32, p, 0x6510)) PORT_F(S32, p, 0x6104) = fn_80286054(lbl_8035F770, p, fn_8023B9F8(p, lbl_80350034), lbl_8035F788[0], lbl_8035F788[0]); else PORT_F(S32, p, 0x6104) = fn_80286054(lbl_8035F780, p, fn_8023B9F8(p, lbl_80350034), lbl_8035F788[0], lbl_8035F788[0]); fn_8028741C(PORT_F(S32, p, 0x6104), 0); } PORT_F(F32, p, 0x610c) = lbl_8035F788[0]; PORT_F(S32, p, 0x6108) = 0; }
