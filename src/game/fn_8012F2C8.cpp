#include "port/types.h"
extern "C" F32 lbl_803D527C[];
extern "C" F32 lbl_80360F44[];
extern "C" F32 lbl_80360F48[];
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int fn_8011A730(char*);
extern "C" float fn_80182684(char*, int);
extern "C" void fn_80119634(char*);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_8011B0F8(char*, int, float);
extern "C" void fn_8012F2C8(char* p) { if ((U16)(ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0) - 0x7000) <= 1) return; PORT_F(F32, p, 0x32c) = lbl_803D527C[0] + lbl_80360F44[0]; if (!PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) return; if (!fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8))) return; float k = lbl_80360F48[0]; if (fn_80182684(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x14) < k) return; fn_80119634(PORT_F(GP(char), p, 0)); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x7000, 1, 1, 0, 1); fn_8011B0F8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0, k); }
