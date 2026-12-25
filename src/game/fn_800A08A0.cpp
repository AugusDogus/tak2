#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_803C5D6C[]; extern "C" char lbl_803692A8[]; extern "C" char CShatterPieces__vtable[];
extern "C" U32 lbl_80405BDC; extern "C" S32 kLayerC0000000;
extern "C" char* fn_801AEEB4(char*, char*); extern "C" void fn_8023B620(char*, int, int); extern "C" int fn_800A0AA0(char*, int);
extern "C" char* fn_800A08A0(char* p, int a, int b, int c, Vec3f* pos, Vec3f* rot, float g, int e, int f, float h) { fn_801AEEB4(p, lbl_803C5D6C); PORT_F(GP(char), p, 0x190) = lbl_803692A8; PORT_F(GP(char), p, 0x30) = CShatterPieces__vtable; PORT_F(S32, p, 0x364) = e; PORT_F(S32, p, 0x368) = f; PORT_F(S32, p, 0x24) = 0; PORT_F(U32, p, 0x10) |= lbl_80405BDC; PORT_F(S32, p, 0x14) = kLayerC0000000; fn_8023B620(p, b, c); PORT_F(Vec3f, p, 0x64) = *pos; PORT_F(Vec3f, p, 0x70) = *rot; PORT_F(F32, p, 0x34c) = g; PORT_F(F32, p, 0x350) = h; PORT_F(S32, p, 0x36c) = 0; PORT_F(Vec3f, p, 0x370).Set(1.0f, 1.0f, 1.0f); fn_800A0AA0(p, a); return p; }
