#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5E5C[];
extern "C" GP(char) lbl_80405778;
extern "C" F32 lbl_8035FEE4[];
extern "C" void fn_8009C0C4(char*, float);
extern "C" void fn_80118F90(char* p, char* self) { for (char* n = PORT_F(GP(char), lbl_80405778, 0x14); n; ) { char* o = PORT_F(GP(char), n, 0); if (o && (PORT_F(S32, o, 0) & lbl_803C5E5C[0].m) == lbl_803C5E5C[0].v && o != self && PORT_F(S32, o, 0x63c)) fn_8009C0C4(o, lbl_8035FEE4[0]); n = n ? PORT_F(GP(char), n, 0x14) : PORT_F(GP(char), lbl_80405778, 0x14); } }
