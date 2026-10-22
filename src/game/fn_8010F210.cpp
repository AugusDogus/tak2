#include "port/types.h"
extern "C" F32 lbl_8035F958[];
extern "C" void fn_80119D18(char*, F32*, F32*);
extern "C" void fn_8010F210(char* p, F32* a, F32* b) { char* q = PORT_F(GP(char), p, 0x330); if (q) fn_80119D18(q, a, b); else { float k = lbl_8035F958[0]; *a = k; *b = k; } }
