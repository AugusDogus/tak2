#include "port/types.h"
#include "math/vec.h"
extern "C" S32 lbl_804050A0;
extern "C" S8 lbl_803A1360[];
extern "C" GP(char) lbl_803A1378[];
extern "C" F32 lbl_8035B608[];
extern "C" F32 lbl_8035B618[];
extern "C" void fn_800AFCD8(char*);
extern "C" void fn_801C0C2C(char*, Vec3f*, int, float, float);
extern "C" void fn_800AE500(char* p) { fn_800AFCD8(p + 0x410); int k = PORT_F(S32, p, 0x40c); if (k == -1) return; Vec3f s = *(Vec3f*)(p + 0x4a0) + *(Vec3f*)(p + 0x4ac); Vec3f m = s * lbl_8035B608[0]; fn_801C0C2C(lbl_803A1378[k], &m, 0, lbl_8035B618[0], (float)lbl_803A1360[k + lbl_804050A0 * 6]); }
