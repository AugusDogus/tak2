#include "port/types.h"
struct E { S32 a, b; };
extern "C" F32 lbl_80378630[];
extern "C" int Controller__HasAnyInput(char* p) { E* e = (E*)p; for (int i = 0; i < 0x13; i++) if (e[i].b) return 1; float k = lbl_80378630[0]; F32* f = (F32*)(p + 0x98); for (int i = 0; i < 0x11; i++) if (__builtin_fabsf(f[i]) > k) return 1; return 0; }
