#include "port/types.h"
struct Q { S32 a, b; };
extern "C" Q lbl_80364D28[];
extern "C" void fn_80160970(char* p) { Q q = lbl_80364D28[0]; char* b = p + 8; PORT_F(GP(char), b, 0x30) = p + 0x180; PORT_F(GP(char), b, 0x34) = p + 0x170; PORT_F(GP(char), b, 0xe4) = p + 0x120; char* s = p + 0x1c0; PORT_F(GP(char), b, 0x40) = p + 0x1b0; PORT_F(Q, s, 0xc) = q; PORT_F(GP(char), s, 8) = p; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x3f8) = s; PORT_F(S32, p, 0x204) = 0; for (int i = 0; i < 15; i++) PORT_F(S32, PORT_F(GP(char), p, 0) + 0x6110, i * 4) = 0; PORT_F(S32, p, 0x200) = 0; }
