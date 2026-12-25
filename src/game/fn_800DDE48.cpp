#include "port/types.h"
extern "C" char lbl_80367B58[];
extern "C" char lbl_80367B38[];
extern "C" char lbl_80367A68[];
extern "C" char lbl_80367C00[];
extern "C" void SfxLoop_Stop(char*);
extern "C" void CFighter__dtor(char*, int);
extern "C" void fn_800DDE48(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80367B58; PORT_F(GP(char), p, 0x1ac) = lbl_80367B38; PORT_F(GP(char), p, 0x4ac) = lbl_80367A68; PORT_F(GP(char), p, 0x30) = lbl_80367C00; if (PORT_F(S32, p, 0x8ac)) { SfxLoop_Stop(p + 0x8ac); PORT_F(S32, p, 0x8ac) = 0; } CFighter__dtor(p, f); }
