#include "port/types.h"
extern "C" F32 lbl_8038B664[];
extern "C" F32 lbl_8038B668[];
extern "C" F32 lbl_8038B66C[];
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" void fn_8030833C(char* self, char* a, char* b, F32* out) { F32* s = PORT_F(GP(F32), a, 8); float cx = Clamp(__builtin_fabsf(s[0]) * PORT_F(F32, b, 0x48), lbl_8038B664[0], lbl_8038B668[0]); float cy = Clamp(__builtin_fabsf(s[1]) * PORT_F(F32, b, 0x4c), lbl_8038B664[0], lbl_8038B668[0]); float w = PORT_F(F32, b, 8); out[0] = 2 * (cx * lbl_8038B66C[0] * w) - w; float h = PORT_F(F32, b, 0xc); out[1] = 2 * (cy * lbl_8038B66C[0] * h) - h; }
