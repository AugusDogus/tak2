#include "port/types.h"
struct P8 { S32 a, b; };
struct A { GP(S32) d; S32 n; S32 cap; S32 grow; S32 a; S32 b; };
extern "C" P8 lbl_80364BD4; extern "C" P8 lbl_80364BDC; extern "C" P8 lbl_80364BE4; extern "C" P8 lbl_80364BEC;
extern "C" char lbl_8036CBD8[]; extern "C" char lbl_8036CCE8[]; extern "C" char lbl_8036CCD0[];
extern "C" void fn_8013DBD8(char*, int, char*); extern "C" void fn_80154C30(char*, int, char*);
extern "C" char* fn_8015E044(char* p, int a, char* b) { fn_8013DBD8(p, a, b); PORT_F(GP(char), p, 4) = lbl_8036CBD8; fn_80154C30(p + 0x110, a, p + 8); PORT_F(GP(char), p, 0x120) = lbl_8036CCE8; char* s = p + 0x120; PORT_F(P8, s, 8) = lbl_80364BD4; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x130) = lbl_8036CCD0; s = p + 0x130; PORT_F(P8, s, 8) = lbl_80364BDC; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x140) = lbl_8036CCD0; s = p + 0x140; PORT_F(P8, s, 8) = lbl_80364BE4; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x150) = lbl_8036CCD0; s = p + 0x150; PORT_F(P8, s, 8) = lbl_80364BEC; PORT_F(GP(char), s, 4) = p; A* l = (A*)(p + 0x170); l->d = new S32[0x40]; l->b = 0; l->grow = 8; l->n = 0; l->cap = 8; l->a = 0; return p; }
