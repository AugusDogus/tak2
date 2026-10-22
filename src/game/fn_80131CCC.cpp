#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_8035F4B4[]; extern "C" char lbl_8035F4A0[];
extern "C" F32 lbl_8036168C[];
extern "C" int fn_8011515C(char*, char*, int);
extern "C" Vec3f fn_8023BA5C(char*, int);
extern "C" float fn_80110A24(char*);
extern "C" void fn_80131CCC(char* p) { PORT_F(S32, p, 0x281c) = !fn_8011515C(PORT_F(GP(char), p, 0), lbl_8035F4B4, 0); PORT_F(S32, p, 0x2820) = !fn_8011515C(PORT_F(GP(char), p, 0), lbl_8035F4A0, 0); PORT_F(S32, p, 0x28bc) = PORT_F(S32, p, 0x2824); float m = lbl_8036168C[0]; if (PORT_F(S32, p, 0x28d4)) { m = fn_8023BA5C(PORT_F(GP(char), p, 0), PORT_F(U8, p, 0x28e0)).y; float y = fn_8023BA5C(PORT_F(GP(char), p, 0), PORT_F(U8, p, 0x28e1)).y; if (y < m) m = y; float h = fn_80110A24(PORT_F(GP(char), p, 0)); if (h < m) m = h; if (m < lbl_8036168C[0]) m = lbl_8036168C[0]; } float old = PORT_F(F32, p, 0x28d8); PORT_F(F32, p, 0x28d8) = m; PORT_F(F32, p, 0x28dc) = m - old; }
