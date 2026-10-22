#include "port/types.h"
extern "C" F32 lbl_80362FB4[];
extern "C" char lbl_80362FA4[];
extern "C" int fn_801C0D14(char*);
extern "C" void fn_801C0BD0(char*, char*, char*, float, float);
extern "C" void fn_801423F0(char* p) { U32 v = PORT_F(U32, p, 0x134); if (!(v & 4)) return; if (v & 0x200) return; char* h = PORT_F(GP(char), p, 0x13c); if (!h || !fn_801C0D14(h)) fn_801C0BD0(lbl_80362FA4, PORT_F(GP(char), p, 0), p + 0x13c, lbl_80362FB4[0], lbl_80362FB4[0]); }
