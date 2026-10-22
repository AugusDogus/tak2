#include "port/types.h"
extern "C" F32 lbl_8035BFC8[];
extern "C" F32 lbl_8035BFCC[];
extern "C" F32 lbl_803D527C[];
extern "C" char lbl_8035BE84[];
extern "C" char lbl_8035BFBC[];
extern "C" void fn_801E8AE8(char*, float);
extern "C" int fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" int fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_801C0BFC(char*, char*, int);
extern "C" int fn_800B773C(char* p, char* a, int b) { int s = PORT_F(S32, p, 0x824); if (s) return 1; float k = lbl_8035BFC8[0]; int one = 1; PORT_F(S32, p, 0xa28) = one; PORT_F(F32, p, 0xa34) = k; PORT_F(S32, p, 0xa24) = one; PORT_F(S32, p, 0xa20) = s; PORT_F(F32, p, 0xa30) = PORT_F(F32, p, 0x91c); fn_801E8AE8(p, k); fn_8028D774(lbl_8035BE84, a, b, 0, 0, 0, k, lbl_8035BFCC[0], lbl_8035BFCC[0], lbl_8035BFCC[0], 0, -1, s, s); fn_8023B8C8(p, 0xa00, 1, 0, 0); fn_801C0BFC(lbl_8035BFBC, p + 0x34, 0); PORT_F(S32, p, 0x960) = one; PORT_F(F32, p, 0x964) = lbl_803D527C[0]; return 1; }
