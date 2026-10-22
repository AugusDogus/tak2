#include "port/types.h"
extern "C" F32 lbl_80364140[];
extern "C" void fn_801535FC(char* p, float d) { float k = lbl_80364140[0]; float v = PORT_F(F32, p, 0x14); if (v == k) return; v -= d; PORT_F(F32, p, 0x14) = v; if (v < k) { PORT_F(F32, p, 0x14) = k; PORT_F(S32, p, 0x10) = 0; } }
