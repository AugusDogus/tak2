#include "port/types.h"
extern "C" F32 lbl_8035C26C[];
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800BC4C0(char* p) { if (!(PORT_F(F32, PORT_F(GP(char), p, 0x908), 0x21c) > lbl_8035C26C[0])) CEnemy_SetState(p, 1); else CEnemy_SetState(p, 7); }
