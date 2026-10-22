#include "port/types.h"
#include "game/vtab.h"
struct G { char pad[0xa8]; VS6(a) virtual void F(); };
struct X4 { char d[4]; virtual ~X4(); };
struct X8 { char d[8]; virtual ~X8(); };
extern "C" GP(G) lbl_80404ED8;
extern "C" void fn_8025B4A0(char*); extern "C" void fn_801AE860(char*); extern "C" void fn_801C1A40(char*, int); extern "C" void fn_802723C0(void);
extern "C" void fn_801AC230(char* p) { lbl_80404ED8->F(); fn_8025B4A0(p + 0x4e0); fn_801AE860(p + 0x480); if (PORT_F(GP(X4), p, 0x6fc)) { fn_801C1A40(PORT_F(GP(char), p, 0x6f8), 0); delete PORT_F(GP(X4), p, 0x6fc); PORT_F(S32, p, 0x6fc) = 0; } if (PORT_F(GP(X8), p, 0x818)) { delete PORT_F(GP(X8), p, 0x818); PORT_F(S32, p, 0x818) = 0; } fn_802723C0(); }
