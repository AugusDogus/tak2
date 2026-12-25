#include "port/types.h"
extern "C" char lbl_80368448[];
extern "C" char lbl_803684F0[];
extern "C" char CZipline__vtable[];
extern "C" void fn_800AEBDC(char*, int);
extern "C" void CSimple__dtor(char*, int);
extern "C" void CZipline__dtor(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80368448; PORT_F(GP(char), p, 0x1ac) = lbl_803684F0; PORT_F(GP(char), p, 0x30) = CZipline__vtable; fn_800AEBDC(p + 0x410, 2); CSimple__dtor(p, f); }
