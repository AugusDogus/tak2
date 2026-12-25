#include "port/types.h"
extern "C" char lbl_80369B18[];
extern "C" char lbl_80369AF8[];
extern "C" char lbl_80369A28[];
extern "C" char CTriggerBox__vtable[];
extern "C" int MemFree(char*);
extern "C" void CFloater__dtor(char*, int);
extern "C" void CTriggerBox__dtor(char* p, int f) { char* q = PORT_F(GP(char), p, 0x540); PORT_F(GP(char), p, 0x190) = lbl_80369B18; PORT_F(GP(char), p, 0x1ac) = lbl_80369AF8; PORT_F(GP(char), p, 0x4ac) = lbl_80369A28; PORT_F(GP(char), p, 0x30) = CTriggerBox__vtable; if (q) MemFree(q); CFloater__dtor(p, f); }
