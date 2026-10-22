#include "port/types.h"
extern "C" F32 lbl_80365B34[];
extern "C" int fn_801727C0(int a, char* p) { return PORT_F(F32, p, 0x14) != lbl_80365B34[0]; }
