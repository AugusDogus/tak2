#include "port/types.h"

extern "C" F32 lbl_8035A5D8[];
extern "C" const F32 lbl_80406F68;
extern "C" float atan2f(float, float);
static inline float Atan2(float y, float x) { float z = 0.0f; if (x == z) { if (y == z) return z; if (y > z) return lbl_80406F68 * lbl_8035A5D8[0]; return -lbl_80406F68 * lbl_8035A5D8[0]; } return atan2f(y, x); }
extern "C" float fn_800A43A0(char* p, int side) { if (!side) { F32* b = (F32*)(p + 0x454); F32* a = (F32*)(p + 0x448);  float t1 = b[1]; return Atan2(a[1] - t1, b[2] - a[2]); } F32* b = (F32*)(p + 0x460); F32* a = (F32*)(p + 0x46c);  return Atan2(b[1] - a[1], -b[2] + a[2]); }
