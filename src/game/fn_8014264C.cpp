#include "port/types.h"
extern "C" char lbl_8036E1F8[];
extern "C" void ScriptThunk_RopeLaunch(void);
extern "C" void ScriptThunk_RopeSwingState(void);
extern "C" int fn_801458FC(char*, int, char*);
extern "C" int AvatarRegisterScriptFunction(char*, void (*)(void), const char*, char*, int);
extern "C" char* fn_8014264C(char* p, int a) { PORT_F(GP(char), p, 4) = lbl_8036E1F8; PORT_F(S32, p, 0) = a; fn_801458FC(p + 0xe4, a, p); PORT_F(S32, p, 0x78) = 0; PORT_F(S32, p, 0x7c) = 0; PORT_F(S32, p, 0x80) = 0; PORT_F(F32, p, 0x74) = 0.0f; PORT_F(F32, p, 0x84) = 4.0f; PORT_F(S32, p, 0xac) = 0; PORT_F(F32, p, 0x94) = 0.0f; AvatarRegisterScriptFunction(PORT_F(GP(char), p, 0), ScriptThunk_RopeLaunch, "RopeLaunch", p, 0); AvatarRegisterScriptFunction(PORT_F(GP(char), p, 0), ScriptThunk_RopeSwingState, "RopeSwingState", p, 0); return p; }
