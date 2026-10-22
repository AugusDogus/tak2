#include "port/types.h"
struct X { char d[0xc]; virtual ~X(); };
extern "C" GP(X) lbl_803A14E4[];
extern "C" S32 lbl_804050E8;
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_800682D0(char*, int, int, int);
extern "C" void fn_800EDF50(int i) { X* o = lbl_803A14E4[i]; S32 f = *(S32*)o; delete o; lbl_803A14E4[i] = 0; int any = 0; for (int k = 0; k < 10; k++) { X* q = lbl_803A14E4[k]; if (q && *(S32*)q) any = 1; } if (!any) { lbl_804050E8 = any; if (f) fn_800682D0(lbl_80404F64, 0, 0, 1); } else lbl_804050E8 = 1; }
