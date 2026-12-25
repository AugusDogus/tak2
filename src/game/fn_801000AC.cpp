#include "port/types.h"
extern "C" char AttachedCamera__vtable[];
extern "C" void fn_80100168(char*, int);
extern "C" void fn_80100610(char*);
extern "C" char* fn_801000AC(char* p, int f) {
PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(GP(char), p, 0xc) = AttachedCamera__vtable; PORT_F(S32, p, 8) = 5;
if (f) fn_80100168(p, f); else fn_80100610(p); return p; }
