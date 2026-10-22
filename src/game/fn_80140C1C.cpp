#include "port/types.h"
extern "C" GP(char) lbl_80405780; extern "C" GP(char) lbl_80405120;
extern "C" int fn_801CE4B4(char*, char*, int, int);
#define U(G, a, b) PORT_F(S32, p, b) = fn_801CE4B4(G, p + a, PORT_F(S32, p, b), 0x14)
extern "C" void fn_80140C1C(char* p) { U(lbl_80405780, 0x4b0, 0x4c4); U(lbl_80405120, 0x8, 0x1c); U(lbl_80405120, 0x74, 0x88); U(lbl_80405120, 0xe0, 0xf4); U(lbl_80405120, 0x14c, 0x160); U(lbl_80405120, 0x1b8, 0x1cc); U(lbl_80405120, 0x368, 0x37c); U(lbl_80405120, 0x224, 0x238); U(lbl_80405120, 0x290, 0x2a4); U(lbl_80405120, 0x2fc, 0x310); U(lbl_80405120, 0x3d4, 0x3e8); }
