#include "port/types.h"
extern "C" const F32 lbl_80406F70;
extern "C" char lbl_8035BF8C[];
extern "C" int fn_800B7140(char*, int);
extern "C" int Sfx_Play3DAtPos(char*, char*, int);
extern "C" int fn_800B7994(char*);
extern "C" int fn_800B7A1C(char*, int);
static inline int Kind(char* m) { return PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), m, 0x80), 0xf0), 0xa); }
extern "C" int fn_800B7044(char* p) { char* m = PORT_F(GP(char), p, 0xa38); int r = fn_800B7140(p, Kind(m)); if (PORT_F(S32, p, 0x824) == 1) { if (!(__builtin_fabsf(PORT_F(F32, p, 0x920)) >= lbl_80406F70)) { Sfx_Play3DAtPos(lbl_8035BF8C, p + 0x34, 0); return 1; } int s = Kind(p); if (s == 0x1400) return 1; if (s == 0x1500) return 1; } if (PORT_F(S32, p, 0xa44)) return fn_800B7994(p); if (!r) return 0; if (fn_800B7A1C(p, Kind(m))) return 1; return 0; }
