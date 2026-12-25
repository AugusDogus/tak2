#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" float fn_8018CF54(float);   // sqrtf
struct Quat {
    F32 x, y, z, w;
    void SetXYZ(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct Mtx44 { F32 m[4][4]; };
// Rotation matrix to quaternion.
extern "C" void fn_8020F814(const Mtx44* m, Quat* q)
{
    float tr = m->m[0][0] + m->m[1][1] + m->m[2][2];
    if (tr > 0.0f) {
        float s = fn_8018CF54(tr + 1.0f);
        q->w = s * 0.5f;
        s = 0.5f / s;
        q->SetXYZ((m->m[1][2] - m->m[2][1]) * s, (m->m[2][0] - m->m[0][2]) * s, (m->m[0][1] - m->m[1][0]) * s);
        return;
    }
    int i = m->m[1][1] > m->m[0][0];
    if (m->m[2][2] > m->m[0][0] && m->m[2][2] > m->m[1][1]) i = 2;
    switch (i) {
    case 0: {
        float s = fn_8018CF54(m->m[0][0] - m->m[1][1] - m->m[2][2] + 1.0f);
        q->x = s * 0.5f;
        s = 0.5f / s;
        q->y = (m->m[0][1] + m->m[1][0]) * s;
        q->z = (m->m[0][2] + m->m[2][0]) * s;
        q->w = (m->m[1][2] - m->m[2][1]) * s;
        break;
    }
    case 1: {
        float s = fn_8018CF54(m->m[1][1] - m->m[2][2] - m->m[0][0] + 1.0f);
        q->y = s * 0.5f;
        s = 0.5f / s;
        q->x = (m->m[1][0] + m->m[0][1]) * s;
        q->z = (m->m[1][2] + m->m[2][1]) * s;
        q->w = (m->m[2][0] - m->m[0][2]) * s;
        break;
    }
    case 2: {
        float s = fn_8018CF54(m->m[2][2] - m->m[0][0] - m->m[1][1] + 1.0f);
        q->z = s * 0.5f;
        s = 0.5f / s;
        q->x = (m->m[2][0] + m->m[0][2]) * s;
        q->y = (m->m[2][1] + m->m[1][2]) * s;
        q->w = (m->m[0][1] - m->m[1][0]) * s;
        break;
    }
    }
}
