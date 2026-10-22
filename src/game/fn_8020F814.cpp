#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
extern const F32 lbl_8037EDA4[];
extern const F32 lbl_8037EDA8[];
extern const F32 lbl_8037EDAC[];
float fn_8018CF54(float);
}
// out a2=4
extern "C" void fn_8020F814(const F32* m, F32* q)
{
    float tr = m[0] + m[5] + m[10];
    if (tr > lbl_8037EDA4[0]) {
        float s = fn_8018CF54(tr + lbl_8037EDA8[0]);
        float inv = lbl_8037EDAC[0] / s;
        q[3] = s * lbl_8037EDAC[0];
        q[0] = (m[6] - m[9]) * inv;
        q[1] = (m[8] - m[2]) * inv;
        q[2] = (m[1] - m[4]) * inv;
        return;
    }
    int i = m[5] > m[0];
    if (m[10] > m[0] && m[10] > m[5])
        i = 2;
    switch (i) {
    case 0: {
        float s = fn_8018CF54(m[0] - m[5] - m[10] + lbl_8037EDA8[0]);
        float inv = lbl_8037EDAC[0] / s;
        q[0] = s * lbl_8037EDAC[0];
        q[1] = (m[1] + m[4]) * inv;
        q[2] = (m[2] + m[8]) * inv;
        q[3] = (m[6] - m[9]) * inv;
        break;
    }
    case 1: {
        float s = fn_8018CF54(m[5] - m[10] - m[0] + lbl_8037EDA8[0]);
        float inv = lbl_8037EDAC[0] / s;
        q[1] = s * lbl_8037EDAC[0];
        q[0] = (m[1] + m[4]) * inv;
        q[2] = (m[6] + m[9]) * inv;
        q[3] = (m[8] - m[2]) * inv;
        break;
    }
    case 2: {
        float s = fn_8018CF54(m[10] - m[0] - m[5] + lbl_8037EDA8[0]);
        float inv = lbl_8037EDAC[0] / s;
        q[2] = s * lbl_8037EDAC[0];
        q[0] = (m[2] + m[8]) * inv;
        q[1] = (m[9] + m[6]) * inv;
        q[3] = (m[1] - m[4]) * inv;
        break;
    }
    }
}
