// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_80354E14[];
extern "C" char lbl_80350034[];
extern "C" int fn_8023B99C(char*, char*);
extern "C" Vec3f fn_8023BE98(char*, int);
extern "C" void fn_8017D44C(char* p) { char* n = 0; int s = PORT_F(S32, p, 0x194); if (s == 1) { char* o = PORT_F(GP(char), p, 0); PORT_F(Vec3f, p, 0x178) = fn_8023BE98(o, fn_8023B99C(o, lbl_80350034)); } else if (s == 13) { char* o = PORT_F(GP(char), p, 0); PORT_F(Vec3f, p, 0x178) = fn_8023BE98(o, fn_8023B99C(o, lbl_80354E14)); } if (PORT_F(GP(char), p, 0x198)) PORT_F(Vec3f, PORT_F(GP(char), p, 0x198), 0x10) = PORT_F(Vec3f, p, 0x178); }
