#include "port/types.h"
extern "C" char lbl_803C5DCC[];
extern "C" char lbl_803681D0[];
extern "C" char lbl_803681B0[];
extern "C" char CTrampoline__vtable[];
extern "C" int fn_80201DFC(char*, char*);
extern "C" char* CTrampoline__ctor(char* p) { fn_80201DFC(p, lbl_803C5DCC); PORT_F(GP(char), p, 0x190) = lbl_803681D0; PORT_F(GP(char), p, 0x1ac) = lbl_803681B0; PORT_F(GP(char), p, 0x30) = CTrampoline__vtable; return p; }
