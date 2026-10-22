#include "port/types.h"
extern "C" F32 lbl_8035B690[];
extern "C" F32 lbl_8035B694[];
static inline float Max(float a, float b) { return a > b ? a : b; }
static inline float Min(float a, float b) { return a < b ? a : b; }
extern "C" void fn_800AF8D8(char* p, float dt) { PORT_F(F32, p, 0x5c) = PORT_F(F32, p, 0x5c) + dt / PORT_F(F32, p, 0xa8); PORT_F(F32, p, 0x5c) = Max(PORT_F(F32, p, 0x5c), lbl_8035B690[0]); PORT_F(F32, p, 0x5c) = Min(PORT_F(F32, p, 0x5c), lbl_8035B694[0]); }
