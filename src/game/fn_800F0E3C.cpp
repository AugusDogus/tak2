#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_8035E2E0[];
extern "C" const F32 lbl_8035E2E4[];
extern "C" const F32 lbl_8035E2F0[];
extern "C" const F32 lbl_8035E2F4[];
extern "C" const F32 lbl_8035E2F8[];
extern "C" void fn_800F0E3C(char* self, F32* s, Vec3f* c, F32* uv, int n) { float w = lbl_8035E2E4[0]; float x = (float)n * w + s[0]; float x2 = x + w; float h = s[3]; float y0 = h + s[1]; float y1 = y0 + h; float kx = lbl_8035E2F0[0], ky = lbl_8035E2F4[0], z0 = lbl_8035E2E0[0]; c[0].Set(x * kx, y0 * ky, z0); c[1].Set(x2 * kx, y0 * ky, z0); c[2].Set(x2 * kx, y1 * ky, z0); c[3].Set(x * kx, y1 * ky, z0); float one = lbl_8035E2F8[0]; uv[0] = z0; uv[1] = z0; uv[2] = one; uv[3] = z0; uv[4] = one; uv[5] = one; uv[6] = z0; uv[7] = one; }
