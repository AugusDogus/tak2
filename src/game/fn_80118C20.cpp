#include "port/types.h"
struct T { S32 v[9]; };
extern "C" T lbl_8035FBD8;
extern "C" void fn_80118EA8(char*, T*, int, char*, int, int, int, int);
extern "C" void fn_80118C20(char* p) { if (PORT_F(S32, p, 0x6320)) return; T t = lbl_8035FBD8; fn_80118EA8(p, &t, 9, p + 0x63b0, 0x28, 9, 4, 0); }
