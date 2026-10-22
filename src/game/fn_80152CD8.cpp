#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5D1C[];
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
extern "C" void fn_80152CD8(char* p, char* o) { if ((PORT_F(S32, o, 0) & lbl_803C5D1C[0].m) == lbl_803C5D1C[0].v) fn_801CA6EC(lbl_803D5340, 0x20014, PORT_F(S32, p, 0), p, o ? o + 0x194 : 0); }
