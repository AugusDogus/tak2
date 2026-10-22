#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { char pad[0x14]; S32 v; char rest[0x20 - 4 - 0x14]; };
extern "C" E lbl_803A0E18[];
extern "C" int fn_800AA44C(char* p) { return lbl_803A0E18[F(int, p, 0x4ec)].v; }
