#include "port/types.h"
extern "C" char* fn_80066874(void);
extern "C" void fn_8011DA38(char*, int);
extern "C" void fn_8011D9E4(char* p, int a) { if (a) { PORT_F(S32, p, 0x50) = a; fn_8011DA38(p, PORT_F(U16, PORT_F(GP(char), fn_80066874(), 0x3a0), 6)); } PORT_F(S32, p, 0x3c0) = 0; PORT_F(S32, p, 0x3d4) = 0; }
