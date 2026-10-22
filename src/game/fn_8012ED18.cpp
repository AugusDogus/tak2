// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct E { S32 id; F32 t; };
extern "C" F32 lbl_803D527C[];
extern "C" F32 lbl_80360F10[];
extern "C" E lbl_803A2BC4[];
extern "C" int fn_8012ED18(char* p, S32* ids, int n) { float t = lbl_803D527C[0]; E* e = lbl_803A2BC4; for (int i = 0; i < n; i++, e++, ids++) { if (!(t < e->t) && e->t != lbl_80360F10[0]) return 0; if (*ids != e->id && *ids != 0xff) return 0; } return 1; }
