#include "port/types.h"
extern "C" F32 lbl_80363180[];
extern "C" int fn_80143D50(char*, int);
static inline bool On(char* q) { bool r = true; if (!PORT_F(S32, q, 0x1b8)) r = false; return r; }
extern "C" int fn_80143CD8(char* p, int v) { if (On(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8))) return 0; if (v == PORT_F(S32, p, 0x80) && PORT_F(F32, p, 0x74) != lbl_80363180[0]) return 0; return fn_80143D50(p, v); }
