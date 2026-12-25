#include "port/types.h"
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void fn_8020B5C8(char*, int);
extern "C" void fn_801E3D78(char*, int);
extern "C" void CSimple_UpdateCollisionMask(char*);
extern "C" void fn_800B6808(char*, int);
extern "C" void fn_800CD6BC(char* p) { if (PORT_F(S32, p, 0x934)) return; switch (PORT_F(S32, p, 0x824)) { case 0: CActor_StartAnimation(p, 0x800, 1, 0, 0); break; case 2: CActor_StartAnimation(p, 0x400, 1, 0, 0); break; } PORT_F(S32, p, 0xa20) = 0; PORT_F(S32, p, 0xa24) = 0; fn_8020B5C8(p, 1); fn_801E3D78(p, 1); PORT_F(S32, p, 0x250) = 0; PORT_F(S32, p, 0x24c) = 1; CSimple_UpdateCollisionMask(p); fn_800B6808(p, 1); }
