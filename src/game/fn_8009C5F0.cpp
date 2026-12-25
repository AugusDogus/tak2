#include "port/types.h"
extern "C" char lbl_80369518[];
extern "C" char lbl_803694F8[];
extern "C" char CPlant__vtable[];
extern "C" void fn_8009FD68(char*);
extern "C" void CSimple__dtor(char*, int);
extern "C" void CPlant__dtor(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80369518; PORT_F(GP(char), p, 0x1ac) = lbl_803694F8; PORT_F(GP(char), p, 0x30) = CPlant__vtable; if (PORT_F(S32, p, 0x40c)) fn_8009FD68(p); CSimple__dtor(p, f); }
