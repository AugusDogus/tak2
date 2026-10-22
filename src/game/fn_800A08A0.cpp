#include "port/types.h"
struct P3 { S32 x, y, z; };
extern "C" char lbl_803C5D6C[]; extern "C" char lbl_803692A8[]; extern "C" char lbl_80369368[];
extern "C" U32 lbl_80405BDC; extern "C" S32 lbl_80405BF4;
extern "C" const F32 lbl_8035A41C[];
extern "C" void fn_801AEEB4(char*, char*); extern "C" void fn_8023B620(char*, int, int); extern "C" int fn_800A0AA0(char*, int);
extern "C" char* fn_800A08A0(char* p, int a, int b, int c, P3* pos, P3* rot, int e, int f, float g, float h) { fn_801AEEB4(p, lbl_803C5D6C); PORT_F(GP(char), p, 0x30) = lbl_80369368; PORT_F(GP(char), p, 0x190) = lbl_803692A8; PORT_F(S32, p, 0x364) = e; PORT_F(S32, p, 0x368) = f; PORT_F(S32, p, 0x24) = 0; PORT_F(U32, p, 0x10) |= lbl_80405BDC; PORT_F(S32, p, 0x14) = lbl_80405BF4; fn_8023B620(p, b, c); PORT_F(P3, p, 0x64) = *pos; PORT_F(P3, p, 0x70) = *rot; PORT_F(F32, p, 0x34c) = g; PORT_F(F32, p, 0x350) = h; PORT_F(S32, p, 0x36c) = 0; float k = lbl_8035A41C[0]; F32* v = (F32*)(p + 0x370); v[0] = k; v[2] = k; v[1] = k; fn_800A0AA0(p, a); return p; }
