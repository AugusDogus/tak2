#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x50]; VS1(a) virtual void Call(char*, int, int, char*, int, char*, float, char*, int); };
extern "C" F32 lbl_803D5278[]; extern "C" F32 lbl_80360540[]; extern "C" F32 lbl_80360544[]; extern "C" F32 lbl_80360548[];
extern "C" V* fn_800863A8(char*, int); extern "C" void fn_8011BDD8(char*, int);
extern "C" void fn_8011E3FC(char* p) { V* o = fn_800863A8(p + 0x50, 1); if (o) { S16 t = (S16)(int)(lbl_803D5278[0] * lbl_80360540[0]); o->Call(PORT_F(GP(char), p, 0x3e0), PORT_F(S32, p, 0x3a4), PORT_F(S32, p, 0x3d4), p + 0x3a8, t, p + 0x3c0, PORT_F(F32, p, 0x3b4), PORT_F(S32, p, 0x3c4) ? p + 0x3c8 : 0, 0); if (PORT_F(S32, p, 0x3c0)) { PORT_F(F32, PORT_F(GP(char), p, 0x3e0), 0x5fb0) = lbl_80360544[0]; PORT_F(S32, p, 0x3c0) = 0; char* w = PORT_F(GP(char), PORT_F(GP(char), p, 0x3e0), 0x5bf8); bool r = false; if (PORT_F(S32, w, 0x1b0) == 13 || PORT_F(S32, w, 0x1b8) == 13 || PORT_F(F32, w, 0xb4) > lbl_80360548[0]) r = true; if (r) fn_8011BDD8(PORT_F(GP(char), PORT_F(GP(char), p, 0x3e0), 0x5bf8), 1); } } }
