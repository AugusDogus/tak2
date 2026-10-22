#include "port/types.h"
extern "C" F32 lbl_803641FC[]; extern "C" F32 lbl_80364200[]; extern "C" F32 lbl_80364204[];
extern "C" const F32 lbl_80406F88;
extern "C" U32 lbl_803C5DFC[];
extern "C" GP(char) lbl_80404EDC;
extern "C" int fn_801169A4(char*, U32*, int, char*, int, float, float, float);
extern "C" int fn_80087078(char*);
extern "C" int fn_801550A4(char*);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" void fn_801553CC(char* p) { float k = lbl_803641FC[0]; int s = 0; PORT_F(S32, p, 0xc) = 0; char* q = PORT_F(GP(char), p, 8); if (fn_801169A4(q, lbl_803C5DFC, 4, q + 0x64dc, 0, lbl_80364204[0], lbl_80406F88 * lbl_80364200[0], lbl_80364204[0]) && fn_80087078(PORT_F(GP(char), PORT_F(GP(char), p, 8), 0x64dc)) && PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 8), 0x64dc), 0x4f0) != PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 8), 0x5bf8), 0x1b8) && fn_801550A4(PORT_F(GP(char), p, 8))) { PORT_F(S32, p, 0xc) = 1; s = 0x11; } else PORT_F(GP(S32), p, 4)[15] = 0; PORT_F(GP(S32), p, 4)[15] = 0; fn_8005559C(lbl_80404EDC + 0x516c, s, 0, k); }
