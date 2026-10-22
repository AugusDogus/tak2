#include "port/types.h"
extern "C" F32 lbl_8035A5D4[];
extern "C" F32 lbl_8035A5D8[];
extern "C" const F32 lbl_80406F68;
extern "C" float fn_8018C24C(float, float);
static inline float Atan2(float y, float x) { float z = lbl_8035A5D4[0]; if (x == z) { if (y == z) return z; if (y > z) return lbl_80406F68 * lbl_8035A5D8[0]; return -lbl_80406F68 * lbl_8035A5D8[0]; } return fn_8018C24C(y, x); }
extern "C" float fn_800A43A0(char* p, int side) { if (!side) { F32* a = (F32*)(p + 0x448); F32* b = (F32*)(p + 0x454); return Atan2(a[1] - b[1], b[2] - a[2]); } F32* a = (F32*)(p + 0x46c); F32* b = (F32*)(p + 0x460); return Atan2(b[1] - a[1], a[2] - b[2]); }
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x450=0,a1+0x45c=0,a1+0x44c=0x3f800000,a1+0x458=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x450=0,a1+0x45c=0,a1+0x44c=0,a1+0x458=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x450=0,a1+0x45c=0,a1+0x44c=0,a1+0x458=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x474=0,a1+0x468=0,a1+0x464=0x3f800000,a1+0x470=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x474=0,a1+0x468=0,a1+0x464=0,a1+0x470=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x474=0,a1+0x468=0,a1+0x464=0,a1+0x470=0
