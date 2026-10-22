#include "port/types.h"
struct O { char pad[0x34]; F32 f34, f38, f3c, f40, f44; };
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F88;
extern const F32 lbl_80385464[];
extern const F32 lbl_80385468[];
extern const F32 lbl_8038546C[];
extern const F32 lbl_80385470[];
float fn_8018CF54(float);
float fn_8018C24C(float, float);
float fn_8018D25C(float);
float fn_8018D424(float);
}
extern "C" void fn_802D8C80(O* o, float a, float b, float c, float d, int n, char* grid)
{
    float dx = b - a;
    float dy = d - c;
    float len = fn_8018CF54(dy * dy + dx * dx);
    float k = lbl_80385464[0];
    float ox = dx * o->f34 + a;
    float scale = len * k;
    float oy = dy * o->f38 + c;
    for (int i = 0; i < n; i++) {
        F32* p = (F32*)(grid + 8 + i * 0x9c);
        for (int j = 4; j; j--) {
            float px = p[0] - oy;
            float py = p[-1] - ox;
            float r = fn_8018CF54(py * py + px * px) / scale;
            float ang;
            if (py == lbl_80385468[0]) {
                if (px == lbl_80385468[0])
                    ang = lbl_80385468[0];
                else if (px > lbl_80385468[0])
                    ang = lbl_80406F68 * k;
                else
                    ang = -lbl_80406F68 * k;
            } else
                ang = fn_8018C24C(px, py);
            float t = py / dx;
            float arg = (t * lbl_80406F88) * o->f40 + ang + o->f44 * lbl_80406F88;
            float cs = fn_8018D25C(arg);
            float off = (r * cs * px / dy) * (o->f3c * lbl_8038546C[0]);
            float arg2 = (t * lbl_80406F88) * o->f40 + ang + o->f44 * lbl_80406F88;
            float ny = ox + py - off;
            float sn = fn_8018D424(arg2);
            p[-1] = ny;
            p[0] = (oy + px) - (r * sn * px / dy) * (o->f3c * lbl_80385470[0]);
            p += 8;
        }
    }
}
