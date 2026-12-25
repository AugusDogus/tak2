#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f CActor_GetBonePos(char*, int);
// Node position of p's actor by value (callers declare Vec3f; was written with an explicit out pointer, host ABI 2026-10-07).
extern "C" Vec3f fn_8015E00C(char* p) { return CActor_GetBonePos(PORT_F(GP(char), p, 0), PORT_F(U8, p, 0x1bc)); }
