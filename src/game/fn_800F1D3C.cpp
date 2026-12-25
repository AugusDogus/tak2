#include "port/types.h"
extern "C" char lbl_8036A198[];
extern "C" int EffectHandle__Release(char*);
extern "C" void fn_800F1D3C(char* p, int f) { PORT_F(GP(char), p, 0x6c) = lbl_8036A198; int z = 0; char* q = p + 0x10; int n = 2; do { EffectHandle__Release(PORT_F(GP(char), q, 0)); PORT_F(GP(char), q, 0) = (char*)z; q += 0x14; } while (--n); EffectHandle__Release(PORT_F(GP(char), p, 0x4c)); PORT_F(GP(char), p, 0x4c) = (char*)n; EffectHandle__Release(PORT_F(GP(char), p, 0x38)); PORT_F(GP(char), p, 0x38) = (char*)n; EffectHandle__Release(PORT_F(GP(char), p, 0x60)); PORT_F(GP(char), p, 0x60) = (char*)n; if (f & 1) delete p; }
