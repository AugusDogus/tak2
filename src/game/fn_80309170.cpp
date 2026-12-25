#include "port/types.h"
extern "C" F32 lbl_8038B85C[];
extern "C" F32 lbl_8038B858[];
extern "C" F32 lbl_803E75B0[];
extern "C" S32 lbl_8040611C;
extern "C" int Distort__InitializeSystem(void) { F32* m = lbl_803E75B0; float z = lbl_8038B85C[0], o = lbl_8038B858[0]; m[0] = o; m[1] = z; m[2] = z; m[3] = z; m[4] = z; m[5] = o; m[6] = z; m[7] = z; m[8] = z; m[9] = z; m[10] = o; m[11] = z; m[12] = z; m[13] = z; m[14] = z; m[15] = o; lbl_8040611C = 1; }
