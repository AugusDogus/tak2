#include "port/types.h"
struct Arr { GP(S32) d; S32 n; S32 cap; S32 grow; S32 a; S32 b; void Init() { d = PORT_NEW_ARR(S32, 8); grow = 8; n = 0; cap = 8; a = 0; b = 0; } };
extern "C" char lbl_80369E98[];
extern "C" char lbl_80369E78[];
extern "C" char lbl_80369DA8[];
extern "C" char lbl_80369F40[];
extern "C" void fn_801E43F0(char*, char*);   // base init (object, type id)
extern "C" void fn_80086240(char*, int);
extern "C" char* fn_80092B50(char* p, char* type) { fn_801E43F0(p, type); PORT_F(GP(char), p, 0x190) = lbl_80369E98; PORT_F(GP(char), p, 0x1ac) = lbl_80369E78; PORT_F(GP(char), p, 0x4ac) = lbl_80369DA8; PORT_F(GP(char), p, 0x30) = lbl_80369F40; fn_80086240(p + 0x5cc, 0); { Arr* arr = PORT_NEW(Arr); if (arr) arr->Init(); PORT_F(GP(Arr), p, 0x7a4) = arr; }   /* game heap (the original new Arr) */ PORT_F(S32, p, 0x7a8) = 0; PORT_F(S32, p, 0x7c0) = 3; PORT_F(S32, p, 0x7ac) = 0; PORT_F(S32, p, 0x7c4) = 0; return p; }
