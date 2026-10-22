#include "port/types.h"
struct E { S32 id; F32 t; };
extern "C" E lbl_803A2BC4[];
extern "C" F32 lbl_80360F08[];
extern "C" F32 lbl_80360F0C[];
extern "C" F32 lbl_803D527C[];
extern "C" void fn_8012EC78(char* p, int id) { if (!id) { float k = lbl_80360F08[0]; for (int i = 0; i < 5; i++) { lbl_803A2BC4[i].id = 0; lbl_803A2BC4[i].t = k; } return; } E a = lbl_803A2BC4[0]; E b = lbl_803A2BC4[1]; E c = lbl_803A2BC4[2]; E d = lbl_803A2BC4[3]; lbl_803A2BC4[0].t = lbl_803D527C[0] + lbl_80360F0C[0]; lbl_803A2BC4[4] = d; lbl_803A2BC4[3] = c; lbl_803A2BC4[2] = b; lbl_803A2BC4[1] = a; lbl_803A2BC4[0].id = id; }
