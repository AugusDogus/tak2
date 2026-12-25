#include "port/types.h"
extern "C" F32 lbl_80360A6C[];
extern "C" char lbl_80360A4C[];
extern "C" void fn_8014C46C(char*, float);
extern "C" void fn_80124098(char*);
extern "C" void fn_80124038(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void CompleteDive(char* p, int x) { PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x5bc) = 0; fn_8014C46C(PORT_F(GP(char), p, 0xf0), PORT_F(F32, p, 0x1c4)); if (!PORT_F(S32, p, 0x1a8)) fn_80124098(p); else if (!(PORT_F(F32, p, 0x1ac) > lbl_80360A6C[0])) fn_80124038(p); else { CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360A4C, 2, x); PORT_F(S32, p, 0x1a4) = 2; } }
