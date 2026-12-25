#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F88;
float fn_8018CF54(float);
float fn_8018C24C(float, float);
float fn_8018D25C(float);
float fn_8018D424(float);
}
struct Vtx { F32 x, y, u, v, r, g, b, a; };
struct Quad { S32 f0; Vtx v[4]; char p84[0x18]; };
struct Twirl { char pad[0x34]; F32 cx, cy, amount, turns, phase; };
static inline float Atan2(float y, float x)
{
    float r;
    if (x == 0.0f) {
        if (y == 0.0f) r = 0.0f;
        else if (!(y <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else
        r = fn_8018C24C(y, x);
    return r;
}
extern "C" void fn_802D8C80(Twirl* o, float x0, float x1, float y0, float y1, int n, Quad* q)
{
    float w = x1 - x0;
    float h = y1 - y0;
    float radius = fn_8018CF54(w * w + h * h) * 0.5f;
    float cx = w * o->cx + x0;
    float cy = h * o->cy + y0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 4; j++) {
            float dx = q[i].v[j].x - cx;
            float dy = q[i].v[j].y - cy;
            float r = fn_8018CF54(dx * dx + dy * dy) / radius;
            float ang = Atan2(dy, dx);
            float t = dx / w;
            float sx = r * fn_8018D25C(ang + t * lbl_80406F88 * o->turns + o->phase * lbl_80406F88) * dy / h;
            float kx = o->amount * 25.0f;
            float nx = cx + dx - sx * kx;
            float sy = r * fn_8018D424(ang + t * lbl_80406F88 * o->turns + o->phase * lbl_80406F88) * dy / h;
            float ky = o->amount * 50.0f;
            float ny = cy + dy - sy * ky;
            q[i].v[j].x = nx;
            q[i].v[j].y = ny;
        }
    }
}
