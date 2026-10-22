#include "port/types.h"
extern "C" char lbl_8036E628[];
extern "C" S32 lbl_8040511C;
extern "C" GP(char) lbl_80405120;
extern "C" GP(char) lbl_80406414;
extern "C" GP(char) lbl_80406418;
extern "C" GP(char) lbl_8040513C;
extern "C" GP(char) lbl_80405780;
extern "C" char lbl_80360174[];
extern "C" char lbl_80360188[];
extern "C" char* fn_801CE078(void*); extern "C" void fn_801CE17C(char*, char*); extern "C" char* fn_8011D528(void*); extern "C" void fn_8011D5B8(char*, char*, char*); extern "C" char* fn_80149CE4(void*); extern "C" void fn_801CEB18(char*, char*); extern "C" void fn_801CE824(char*, char*); extern "C" void fn_8014A70C(char*);
extern "C" char* fn_8011C8FC(char* p) { PORT_F(GP(char), p, 0x78) = lbl_8036E628; char* t = p + 0x78; PORT_F(S32, t, 4) = 0; PORT_F(S32, t, 8) = 0; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, p, 0x88) = 0; PORT_F(S32, p, 0) = 0; if (!lbl_8040511C) { lbl_80405120 = fn_801CE078(operator new(0xc)); fn_801CE17C(lbl_80405120, lbl_80360174); lbl_80406414 = fn_8011D528(operator new(0x24)); fn_8011D5B8(lbl_80406414, lbl_80405120, lbl_80405780); lbl_80406418 = lbl_8040513C = fn_80149CE4(operator new(0x30)); fn_801CEB18(lbl_80406414, lbl_80406418); fn_801CE824(lbl_80406414, lbl_80360188); fn_8014A70C(lbl_80406418); } lbl_8040511C++; return p; }
