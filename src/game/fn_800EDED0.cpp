#include "port/types.h"
extern "C" GP(char) lbl_803A14E4[];
extern "C" S32 lbl_804050E8;
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_800682D0(char*, int, int, int);
extern "C" void fn_800EDED0(char* p) { for (int i = 0; i <= 9; i++) { if (!lbl_803A14E4[i]) { lbl_803A14E4[i] = p; PORT_F(S32, p, 4) = i; if (PORT_F(S32, p, 0)) { lbl_804050E8 = 1; fn_800682D0(lbl_80404F64, 1, 0, 0); } return; } } }
