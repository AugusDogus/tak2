#include "port/types.h"
extern "C" char lbl_80379690[];
extern "C" char lbl_80379750[];
extern "C" void fn_801B2934(char*, int);
extern "C" void fn_8025013C(char*, int);
extern "C" void fn_80182F64(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80379690; PORT_F(GP(char), p, 0x30) = lbl_80379750; fn_801B2934(p + 0x190, 0); fn_8025013C(p, f); }
