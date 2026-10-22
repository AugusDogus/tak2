#include "port/types.h"
extern "C" F32 lbl_803616B8[];
extern "C" F32 lbl_803616BC[];
extern "C" F32 lbl_803616C0[];
extern "C" const F32 lbl_80406F68;
extern "C" const F32 lbl_80406F6C;
extern "C" void fn_801327D8(char* p, float a) { float k = lbl_803616B8[0]; F32* v = (F32*)(PORT_F(GP(char), p, 0) + 0x70); v[0] = k; v[1] = PORT_F(F32, p, 0x27f0); v[2] = k; float t = PORT_F(F32, p, 0x27f0) * a + PORT_F(F32, PORT_F(GP(char), p, 0), 0x370); if (t > lbl_803616BC[0] || !(t >= lbl_803616C0[0])) t = k; float pi = lbl_80406F68; char* q = PORT_F(GP(char), p, 0); while (t < -pi) t += lbl_80406F6C; while (t > pi) t -= lbl_80406F6C; PORT_F(F32, q, 0x36c) = t; }
