#include "port/types.h"
struct N8 { S32 a, b; };
extern "C" N8 lbl_8035E038;
extern "C" char lbl_8034FECC[];
extern "C" void fn_80190CB4(char*, const char*);
extern "C" void fn_801CE860(char*, char*);
extern "C" int fn_800EA2C4(char* p, const char* s) { char buf[100]; *(N8*)buf = lbl_8035E038; fn_80190CB4(buf, s); for (int i = 0; buf[i]; i++) if (buf[i] == '.') { buf[i] = 0; break; } fn_80190CB4(buf, lbl_8034FECC); fn_801CE860(PORT_F(GP(char), p, 0), buf); return 1; }
