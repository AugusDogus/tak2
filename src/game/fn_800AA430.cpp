#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E_fn_800AA430 { S32 a; S32 v; char pad[24]; };
extern "C" { extern E_fn_800AA430 lbl_803A0E18[]; }
extern "C" int fn_800AA430(char* p) { return lbl_803A0E18[F(int, p, 0x4ec)].v; }
