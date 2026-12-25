#include "port/types.h"
extern "C" char lbl_803D617C[];
extern "C" int ParticleEmitter_Kill(char*);
extern "C" int fn_801C0D14(char*);
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_801C0ED8(char*);
extern "C" void fn_80278990(char*, char*);
extern "C" void fn_8017CD7C(char* p) { PORT_F(S32, p, 0x16c) = 0; PORT_F(S32, p, 0x190) = 0; if (PORT_F(GP(char), p, 0x174)) { ParticleEmitter_Kill(PORT_F(GP(char), p, 0x174)); PORT_F(S32, p, 0x174) = 0; } PORT_F(S32, p, 0x18c) = -1; PORT_F(S32, PORT_F(GP(char), p, 0), 0x6374) = -1; if (PORT_F(GP(char), p, 0x19c)) { if (fn_801C0D14(PORT_F(GP(char), p, 0x19c))) SfxLoop_Stop(p + 0x19c); fn_801C0ED8(p + 0x19c); PORT_F(S32, p, 0x19c) = 0; } if (PORT_F(GP(char), p, 0x198)) { fn_80278990(lbl_803D617C, PORT_F(GP(char), p, 0x198)); if (PORT_F(GP(char), p, 0x198)) delete PORT_F(GP(char), p, 0x198); PORT_F(S32, p, 0x198) = 0; } }
