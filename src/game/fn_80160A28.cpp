#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_800862D4(char*, int);
extern "C" int fn_80086358(char*, int);
extern "C" void fn_8011E288(char*, int);
extern "C" void fn_8011E6A8(char*, int);
// weapon block of the player at +0x5bfc: flag set at +0x50, mode at +0x3a4
static inline void SetMode(char* w, int m) { fn_80086358(w + 0x50, 0x34); PORT_F(S32, w, 0x3a4) = m; }
extern "C" void fn_80160A28(char* p) {
    CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x1b00, 0, 0, 0, 1);
    PORT_F(S32, p, 0x1f8) = 0;
    fn_800862D4(PORT_F(GP(char), p, 0) + 0x5c4c, 0x34);
    SetMode(PORT_F(GP(char), p, 0) + 0x5bfc, 4);
    fn_8011E288(PORT_F(GP(char), p, 0) + 0x5bfc, 1);
    fn_8011E6A8(PORT_F(GP(char), p, 0) + 0x5bfc, 1);
}
