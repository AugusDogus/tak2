#include "port/types.h"
extern "C" char lbl_8036E1F8[];
extern "C" const F32 lbl_80362FE0[];
extern "C" const F32 lbl_80362FE4[];
extern "C" char lbl_80362FC4[];
extern "C" char lbl_80362FD0[];
extern "C" void fn_801825D0(void);
extern "C" void fn_801825F4(void);
extern "C" void fn_801458FC(char*, int, char*);
extern "C" void fn_8011501C(char*, void (*)(void), char*, char*, int);
extern "C" char* fn_8014264C(char* p, int a) { PORT_F(GP(char), p, 4) = lbl_8036E1F8; PORT_F(S32, p, 0) = a; fn_801458FC(p + 0xe4, a, p); PORT_F(F32, p, 0x84) = lbl_80362FE4[0]; PORT_F(S32, p, 0xac) = 0; PORT_F(F32, p, 0x94) = lbl_80362FE0[0]; PORT_F(S32, p, 0x78) = 0; PORT_F(S32, p, 0x7c) = 0; PORT_F(S32, p, 0x80) = 0; PORT_F(F32, p, 0x74) = lbl_80362FE0[0]; fn_8011501C(PORT_F(GP(char), p, 0), fn_801825D0, lbl_80362FC4, p, 0); fn_8011501C(PORT_F(GP(char), p, 0), fn_801825F4, lbl_80362FD0, p, 0); return p; }
