#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" char lbl_8034BBF0[];
extern "C" void fn_801198E4(char*, int);
extern "C" void fn_8003AEE4(char*, char*, int, int, int);
extern "C" void fn_80117C80(char* p) { int n = PORT_F(S32, p, 0x6524); if (n <= 7) fn_801198E4(p, n + 1); fn_8003AEE4(PORT_F(GP(char), lbl_80404EDC, 0x54a0), lbl_8034BBF0, 0, 0, 1); }
