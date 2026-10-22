#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_8035E2B8[];
extern "C" const F32 lbl_8035E2BC[];
extern "C" const F32 lbl_8035E2C0[];
extern "C" const F32 lbl_8035E2C4[];
extern "C" void fn_800F0C84(char* self, F32* s, Vec3f* c, F32* uv) { float x = s[0], z = s[2]; float w; if (PORT_F(S32, s, 0x18)) w = x - z; else w = x + z; float y = s[1]; float y2 = y + s[3]; float kx = lbl_8035E2B8[0], ky = lbl_8035E2BC[0], z0 = lbl_8035E2C0[0]; c[0].Set(x * kx, y * ky, z0); c[1].Set(w * kx, y * ky, z0); c[2].Set(w * kx, y2 * ky, z0); c[3].Set(x * kx, y2 * ky, z0); float one = lbl_8035E2C4[0]; uv[0] = z0; uv[1] = z0; uv[2] = one; uv[3] = z0; uv[4] = one; uv[5] = one; uv[6] = z0; uv[7] = one; }
