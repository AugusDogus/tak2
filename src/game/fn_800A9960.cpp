#include "port/types.h"
extern "C" char lbl_80369B18[];
extern "C" char lbl_80369AF8[];
extern "C" char lbl_80369A28[];
extern "C" char lbl_80369BC0[];
extern "C" void fn_801BAC74(char*);
extern "C" void fn_801E210C(char*, int);
extern "C" void fn_800A9960(char* p, int f) { char* q = PORT_F(GP(char), p, 0x540); PORT_F(GP(char), p, 0x190) = lbl_80369B18; PORT_F(GP(char), p, 0x1ac) = lbl_80369AF8; PORT_F(GP(char), p, 0x4ac) = lbl_80369A28; PORT_F(GP(char), p, 0x30) = lbl_80369BC0; if (q) fn_801BAC74(q); fn_801E210C(p, f); }
