#include "port/types.h"
extern "C" F32 lbl_8035A190[];
extern "C" F32 lbl_8035A194[];
extern "C" F32 lbl_8035A198[];
extern "C" F32 lbl_8035A19C[];
extern "C" F32 lbl_803A0A94[];
extern "C" float fn_8018C698(float, float);
extern "C" float fn_8018D35C(float);
extern "C" void fn_801E2320(char*, float);
extern "C" void fn_8009B50C(char* p) { if (PORT_F(S32, p, 0x4b8)) return; float k = lbl_8035A190[0]; int i = (int)fn_8018D35C(fn_8018C698(PORT_F(F32, p, 0x610) * k, lbl_8035A194[0]) * lbl_8035A198[0]); fn_801E2320(p, PORT_F(F32, p, 0x5f4) + (lbl_803A0A94[i] * k + lbl_8035A19C[0])); }
