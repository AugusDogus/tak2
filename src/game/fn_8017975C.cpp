#include "port/types.h"
extern "C" F32 lbl_80365FE4[];
extern "C" F32 lbl_80365FE8[];
extern "C" F32 lbl_80365FEC[];
extern "C" F32 lbl_80365FF0[];
extern "C" F32 lbl_80365FF4[];
extern "C" float fn_8017975C(float x) { if (x < lbl_80365FE4[0]) x = x + lbl_80365FE8[0]; else if (x < lbl_80365FEC[0]) { x = (x - lbl_80365FE4[0]) * lbl_80365FF0[0]; x = x * lbl_80365FF4[0] + lbl_80365FF4[0]; } else x = x * lbl_80365FE8[0]; return x; }
