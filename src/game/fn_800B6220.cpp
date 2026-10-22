#include "port/types.h"
struct L { GP(GP(S32)) data; S32 n; };
extern "C" L lbl_803C6080[];
extern "C" S32* fn_800B6220(int id) { if (!lbl_803C6080[0].n) return 0; for (int i = 0; i < lbl_803C6080[0].n; i++) { S32* o = lbl_803C6080[0].data[i]; if (*o == id) return o; } return 0; }
