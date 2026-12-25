#include "port/types.h"
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int fn_8011A730(char*);
extern "C" float fn_80182684(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_8011B0F8(char*, int, float);
extern "C" void fn_80119700(char*);
extern "C" void fn_8012F3AC(char* p) { if ((S16)ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0) == 0x7200) return; if ((S16)ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0) == 0x7201) return; if (!PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) return; if (!fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8))) return; char* g = PORT_F(GP(char), p, 0); float k = PORT_F(F32, g, 0x324); if (fn_80182684(PORT_F(GP(char), g, 0x5bf8), 0x14) < k) return; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x7200, 1, 1, 0, 1); g = PORT_F(GP(char), p, 0); fn_8011B0F8(PORT_F(GP(char), g, 0x5bf8), 0, PORT_F(F32, g, 0x324)); fn_80119700(PORT_F(GP(char), p, 0)); }
