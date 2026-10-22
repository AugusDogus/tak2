#include "port/types.h"
extern "C" char lbl_803C5E9C[];
extern "C" char lbl_80367B58[];
extern "C" char lbl_80367B38[];
extern "C" char lbl_80367A68[];
extern "C" char lbl_80367C00[];
extern "C" void fn_80092B50(char*, char*);
extern "C" char* fn_800DDDD4(char* p) { fn_80092B50(p, lbl_803C5E9C); PORT_F(GP(char), p, 0x190) = lbl_80367B58; PORT_F(GP(char), p, 0x1ac) = lbl_80367B38; PORT_F(GP(char), p, 0x4ac) = lbl_80367A68; PORT_F(GP(char), p, 0x30) = lbl_80367C00; for (int i = 0; i < 4; i++) { } return p; }
