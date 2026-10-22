#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" char* fn_800863A8(char*, int);
extern "C" V3* fn_8011E364(V3* out, char* q) { char* r = fn_800863A8(q + 0x50, 1); V3 t; if (r) { F32* s = (F32*)(PORT_F(GP(char), r, 0x30) + 0x40); V3 u; u.x = s[0]; u.y = s[1]; u.z = s[2]; t = u; } *out = t; return out; }
