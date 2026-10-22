#include "port/types.h"
extern "C" char lbl_80351D48[];
extern "C" char* fn_80190DEC(char*, const char*);
extern "C" U32 fn_80190E70(const char*);
extern "C" char* fn_8026C034(void);
extern "C" char* fn_8026C1CC(char*, char*);
extern "C" char* fn_8026C3A4(char*, char*, char*);
// Returns the paired path node (callers keep r3; retlive 2026-10-06).
extern "C" char* fn_8016AB04(char* p) { U8 buf[64]; fn_80190DEC((char*)buf, PORT_F(GP(char), p, 4)); if (buf[fn_80190E70((char*)buf) - 1] == 'A' || buf[fn_80190E70((char*)buf) - 1] == 'a') buf[fn_80190E70((char*)buf) - 1] = 'b'; else if (buf[fn_80190E70((char*)buf) - 1] == 'B' || buf[fn_80190E70((char*)buf) - 1] == 'b') buf[fn_80190E70((char*)buf) - 1] = 'a'; char* o = fn_8026C034(); return fn_8026C3A4(o, (char*)buf, fn_8026C1CC(fn_8026C034(), lbl_80351D48)); }
