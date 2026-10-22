#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8038B660[];
extern "C" void fn_80308198(char* self, char* a, char* x, char* b, F32* out) { Vec3f* n = PORT_F(GP(Vec3f), a, 8); Vec3f* s = (Vec3f*)(a + 0xc4); float d = (*n * *s).Ref().Sum(); Vec3f t = *n * (d + d); Vec3f e = t - *s; float k = lbl_8038B660[0]; float w = PORT_F(F32, b, 8); out[0] = (e.x * k + k) * w * 2 - w; float h = PORT_F(F32, b, 0xc); out[1] = (e.y * k + k) * h * 2 - h; }
