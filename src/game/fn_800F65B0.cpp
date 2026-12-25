#include "port/types.h"
extern "C" int fn_8012A234(char*);
extern "C" char* CAvatar_GetMount(char*);
extern "C" int fn_8012A23C(char*);
extern "C" void fn_800F65B0(char* p, int m, char* o, S32* out) { if (m != 4) return; if (fn_8012A234(o)) { int k = PORT_F(S32, CAvatar_GetMount(o), 0x1fc); if (k != 0x26 && k != 0x1a && k != 0xf) return; } else if (!fn_8012A23C(o)) return; *out = 1; }
