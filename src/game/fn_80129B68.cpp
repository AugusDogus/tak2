#include "port/types.h"
extern "C" char lbl_8036B4A0[];
extern "C" char lbl_8036D610[];
extern "C" char lbl_8036B540[];
extern "C" char lbl_8036B520[];
extern "C" void fn_8011F294(char*, int, char*);
extern "C" void fn_80128FB0(char*, int, char*);
extern "C" void fn_80155534(char*, int, char*);
extern "C" void fn_8017A808(char*, int, char*);
extern "C" char* fn_80129B68(char* p, int a) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036B4A0; fn_8011F294(p + 0x10, a, p); fn_80128FB0(p + 0x1b4, a, p); fn_80155534(p + 0x2b8, a, p); fn_8017A808(p + 0x3e0, a, p); char* t = p + 0x508; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, 0x508) = 0; PORT_F(GP(char), t, 4) = lbl_8036B540; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; PORT_F(S32, t, 8) = 0; t = p + 0x520; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, 0x520) = 0; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; PORT_F(GP(char), t, 4) = lbl_8036B520; PORT_F(S32, t, 8) = 0; PORT_F(S32, p, 0x53c) = 0; PORT_F(S32, p, 0x538) = 0; PORT_F(S32, p, 0x540) = 0; return p; }
