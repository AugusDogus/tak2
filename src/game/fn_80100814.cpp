#include "port/types.h"
#include "game/vtab.h"
struct V { VS8(a) VS2(b) virtual char* F(int); };
extern "C" GP(V) gInput;
extern "C" F32 lbl_803D5278[];
extern "C" F32 lbl_8035F170[];
extern "C" void fn_80215F50(char*, float);
extern "C" void fn_802161F4(char*, float);
extern "C" void Camera__ComputeScriptedLookAt(char*, int);
extern "C" void fn_80100814(char* p, int a) { char* st = gInput->F(PORT_F(S32, PORT_F(GP(char), p, 0x34), 0x60fc)); float y = PORT_F(F32, PORT_F(GP(char), p, 0x34), 0x36c); float dt = lbl_803D5278[0]; float ax = PORT_F(S32, st, 0xdc) ? PORT_F(F32, st, 0xa0) : lbl_8035F170[0]; float sx = -ax; sx = sx * (__builtin_fabsf(sx) * dt); float ay = PORT_F(S32, st, 0xdc) ? PORT_F(F32, st, 0x9c) : lbl_8035F170[0]; float sy = -ay; sy = sy * (__builtin_fabsf(sy) * dt); PORT_F(F32, PORT_F(GP(char), p, 0x34), 0x36c) = y + sy; fn_80215F50(p, sy); fn_802161F4(p, sx); Camera__ComputeScriptedLookAt(p, a); }
