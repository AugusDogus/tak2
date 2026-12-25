// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float CameraLOD__GetNearestCameraDistance(void *arg0, F32 *arg1) {
    int n = *(S32 *)((char *)arg0 + 0x3C);
    float best = 3.39e+38f;
    if (n > 0) {
        GP(void) *it = (GP(void) *)((char *)arg0 + 0x40);
        F32 d[3];
        F32 q[3];
        F32 *pd = d;
        F32 *pq = q;
        void *cur;
        float ax, ay, az;
        F32 *m;
        float dx, dy, dz;
        float sq, t1, t2, s;
        int i;
        for (i = n; i != 0; --i) {
            cur = *it;
            it++;
            if (cur != 0) {
                ax = arg1[0];
                ay = arg1[1];
                az = arg1[2];
                m = (F32 *)cur;
                dx = (az * m[8] + (ax * m[0] + ay * m[4])) + m[12];
                dy = (az * m[9] + (ax * m[1] + ay * m[5])) + m[13];
                dz = (az * m[10] + (ax * m[2] + ay * m[6])) + m[14];
                d[0] = dx;
                d[1] = dy;
                d[2] = dz;
                sq = dx * dx;
                t1 = pd[1];
                t2 = pd[2];
                q[0] = sq;
                q[1] = t1 * t1;
                q[2] = t2 * t2;
                s = sq + pq[1] + pq[2];
                if (!(s >= best)) {
                    best = s;
                }
            }
        }
    }
    return best;
}
}
