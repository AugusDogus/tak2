#include "port/types.h"
extern "C" float lbl_8037ED90[];
extern "C" float lbl_80406F88;
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018D424(float);
extern "C" void fn_8020F25C(F32* q, float a, float b, float c) {
    float hx = a * lbl_8037ED90[0];
    float hz = c * lbl_8037ED90[0];
    float hy = b * lbl_8037ED90[0];
    float cx = fn_8018D25C(hx * lbl_80406F88);
    float cy = fn_8018D25C(hy * lbl_80406F88);
    float cz = fn_8018D25C(hz * lbl_80406F88);
    float sx = fn_8018D424(hx * lbl_80406F88);
    float sy = fn_8018D424(hy * lbl_80406F88);
    float sz = fn_8018D424(hz * lbl_80406F88);
    float syz = sy * sz;
    float t13 = (sx * sy) * cz;
    float t12 = (sx * cy) * sz;
    float cyz = cy * cz;
    float cxsy = cx * sy;
    q[2] = (cx * cy) * sz - t13;
    q[3] = cx * cyz + sx * syz;
    q[1] = cxsy * cz + t12;
    q[0] = sx * cyz - cx * syz;
}
