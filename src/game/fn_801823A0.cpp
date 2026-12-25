#include "port/types.h"
extern "C" char lbl_8036EA28[];
extern "C" char TakBanjoCamera__vtable[];
extern "C" char lbl_80345390[];
extern "C" void EventListener__Destroy(char*, int);
extern "C" void TakBanjoCamera__dtor(char* p, int f) { PORT_F(GP(char), p, 0x144) = lbl_8036EA28; PORT_F(GP(char), p, 0xc) = TakBanjoCamera__vtable; EventListener__Destroy(p + 0x12c, 0); PORT_F(GP(char), p, 0xc) = lbl_80345390; if (f & 1) delete p; }
