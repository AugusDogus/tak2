#include "port/types.h"
struct R { S32 w[5]; };
extern "C" GP(char) lbl_804056A0;
extern "C" void fn_801C239C(char*, char*);
extern "C" void fn_801C1D78(char*, char*);
extern "C" void fn_8011D124(char* p) { if (PORT_F(GP(char), p, 0)) { fn_801C239C(lbl_804056A0, PORT_F(GP(char), p, 0)); fn_801C1D78(lbl_804056A0, PORT_F(GP(char), p, 0)); } PORT_F(R, p, 0x1c) = PORT_F(R, p, 8); PORT_F(GP(char), p, 0x30) = p + 8; PORT_F(GP(char), p, 0x74) = PORT_F(S32, p, 4) ? p + 0x34 : p + 0x48; PORT_F(GP(char), p, 0xa4) = p + 0xa0; }
