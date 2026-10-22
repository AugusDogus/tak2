#include "port/types.h"
extern "C" char lbl_803C5E5C[];
extern "C" char lbl_8036DD90[];
extern "C" char lbl_8036DD70[];
extern "C" char lbl_8036DCA0[];
extern "C" char lbl_8036DE38[];
extern "C" void fn_801E43F0(char*, char*);
extern "C" void fn_80099C5C(char*);
extern "C" char* fn_80099A54(char* p) { fn_801E43F0(p, lbl_803C5E5C); PORT_F(GP(char), p, 0x190) = lbl_8036DD90; PORT_F(GP(char), p, 0x1ac) = lbl_8036DD70; PORT_F(GP(char), p, 0x4ac) = lbl_8036DCA0; PORT_F(GP(char), p, 0x30) = lbl_8036DE38; PORT_F(S32, p, 0x5d4) = 0; PORT_F(S32, p, 0x5d8) = -1; fn_80099C5C(p); return p; }
