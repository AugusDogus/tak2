#include "port/types.h"
extern "C" char lbl_80364770[];
extern "C" void fn_801554D0(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_80157A98(char*);
extern "C" void fn_80157AD8(char* p) { fn_801554D0(p + 0xf4); char* q = PORT_F(GP(char), p, 0); if (PORT_F(S32, PORT_F(GP(char), q, 0x5bf8), 0x1b8) == 10) CActor_SetAnimScriptVarInt(q, lbl_80364770, 0, 0); fn_80157A98(p); }
