#include "port/types.h"
extern "C" char lbl_803681D0[];
extern "C" char lbl_803681B0[];
extern "C" char CTrampoline__vtable[];
extern "C" void CSimple__dtor(char*, int);
extern "C" void CTrampoline__dtor(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803681D0; PORT_F(GP(char), p, 0x1ac) = lbl_803681B0; PORT_F(GP(char), p, 0x30) = CTrampoline__vtable; CSimple__dtor(p, f); }
