#include "port/types.h"
extern "C" char lbl_8036ABF8[];
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_80177B80(char*, int);
extern "C" void CTextItem_dtor(char*, int);
extern "C" void fn_8016B630(char* p, int f) { PORT_F(GP(char), p, 4) = lbl_8036ABF8; SfxLoop_Stop(p + 0x98c); SfxLoop_Stop(p + 0x990); SfxLoop_Stop(p + 0x978); SfxLoop_Stop(p + 0x97c); SfxLoop_Stop(p + 0x984); SfxLoop_Stop(p + 0x988); SfxLoop_Stop(p + 0x980); SfxLoop_Stop(p + 0x994); fn_80177B80(p + 0xa5c, 2); CTextItem_dtor(p + 0x748, 2); CTextItem_dtor(p + 0x55c, 2); CTextItem_dtor(p + 0x370, 2); CTextItem_dtor(p + 0x184, 2); if (f & 1) operator delete(p); }
