#include "port/types.h"
extern "C" F32 lbl_8035BFB8[];
extern "C" void CEnemy_SetState(char*, int);
extern "C" int fn_800B7704(char* p) { PORT_F(F32, p, 0x830) = lbl_8035BFB8[0]; CEnemy_SetState(p, 5); return 1; }
