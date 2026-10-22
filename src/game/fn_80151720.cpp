#include "port/types.h"
extern "C" char lbl_8036C2C8[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036C350[];
extern "C" void fn_8011E7A4(char*, int, char*);
extern "C" void fn_80156ED8(char*, int, char*);
extern "C" void fn_80156274(char*, int, char*);
extern "C" void fn_8017B40C(char*, int, char*);
extern "C" char* fn_80151720(char* p, int a) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036C2C8; fn_8011E7A4(p + 0x10, a, p); fn_80156ED8(p + 0x1bc, a, p); fn_80156274(p + 0x354, a, p); fn_8017B40C(p + 0x4c4, a, p); char* t = p + 0x6f0; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, 0x6f0) = 0; PORT_F(GP(char), t, 4) = lbl_8036C350; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; PORT_F(S32, t, 8) = 0; return p; }
