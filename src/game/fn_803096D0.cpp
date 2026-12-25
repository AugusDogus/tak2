#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" S32 lbl_8040611C;
extern "C" void Distort__SetEffectTransform(char* p, V3* a, V3* b) { if (!lbl_8040611C) return; PORT_F(V3, p, 0x48) = *a; PORT_F(V3, p, 0x54) = *b; }
