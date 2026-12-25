#include "port/types.h"
extern "C" char lbl_80366E40[];
extern "C" char lbl_80366E20[];
extern "C" char lbl_80366D50[];
extern "C" char lbl_80366EE8[];
extern "C" int CFloater__ctor(char*);
extern "C" char* fn_800E1A5C(char* p) { CFloater__ctor(p); PORT_F(GP(char), p, 0x190) = lbl_80366E40; PORT_F(GP(char), p, 0x1ac) = lbl_80366E20; PORT_F(GP(char), p, 0x4ac) = lbl_80366D50; PORT_F(GP(char), p, 0x30) = lbl_80366EE8; return p; }
