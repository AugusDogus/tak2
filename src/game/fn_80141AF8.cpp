#include "port/types.h"
extern "C" F32 lbl_80362F64[];
extern "C" F32 lbl_80362F68[];
extern "C" char lbl_80362F5C[];
extern "C" int fn_8011A730(char*);
extern "C" float fn_80182684(char*, int);
extern "C" void fn_80131DD0(char*);
extern "C" int ts_GetVarInt(char*, int, char*);
static inline bool Has(char* g) { int x = ts_GetVarInt(PORT_F(GP(char), PORT_F(GP(char), g, 0x6364), 0x80), 3, lbl_80362F5C); bool r = true; if (!x) r = false; return r; }
extern "C" void fn_80141AF8(char* p) { char* g = PORT_F(GP(char), p, 0); if (PORT_F(S32, g, 0x32c) == 0xb) { float k; if (fn_8011A730(PORT_F(GP(char), g, 0x5bf8)) && (g = PORT_F(GP(char), p, 0), k = PORT_F(F32, g, 0x2ec), !(fn_80182684(PORT_F(GP(char), g, 0x5bf8), 0x14) < k)) && PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x27f8) > lbl_80362F64[0]) PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x27f8) = lbl_80362F64[0]; else if (PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x27f8) > lbl_80362F68[0]) PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x27f8) = lbl_80362F68[0]; } fn_80131DD0(PORT_F(GP(char), p, 0xf0)); if (PORT_F(U32, p, 0x134) & 4) { if (Has(PORT_F(GP(char), p, 0))) PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x27f4) = 4; } }
