#include "port/types.h"
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
extern F32 lbl_80380864[], lbl_80380868[], lbl_8038086C[], lbl_80380870[], lbl_80380874[];
}
struct V3 { F32 x, y, z; };
struct M33 { F32 m[9]; };

static inline void Mul(M33& o, const F32* a, const F32* b) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            o.m[r * 3 + c] = a[r * 3 + 0] * b[0 * 3 + c] + a[r * 3 + 1] * b[1 * 3 + c] + a[r * 3 + 2] * b[2 * 3 + c];
        }
    }
}

// Orientation of path node i for the matrix m: R = B(i) * m, the direction of travel d = (pos(i) - pos(i-1)) mapped through R and
// normalised (fallback axes when it is degenerate or lies on the x axis), then the frame built from that direction multiplied
// with the node's own basis B(i) (nodes are 0x34 bytes, basis at +4, position at +0x28) is written to out.
extern "C" void fn_80240DCC(char* p, int i, F32* m, F32* out) {
    char* n = F(char*, p, 0xc) + i * 0x34;
    PORT_TEMP0(M33, R);
    Mul(R, (F32*)(n + 4), m);
    PORT_TEMP0(M33, m8);
    m8 = R;
    n = F(char*, p, 0xc) + i * 0x34;
    V3 d;
    d.x = F(float, n, 0x28) - F(float, n, -0xc);
    d.y = F(float, n, 0x2c) - F(float, n, -8);
    d.z = F(float, n, 0x30) - F(float, n, -4);
    V3 r;
    r.x = d.x * m8.m[0] + d.y * m8.m[1] + d.z * m8.m[2];
    r.z = d.x * m8.m[6] + d.y * m8.m[7] + d.z * m8.m[8];
    r.y = d.x * m8.m[3] + d.y * m8.m[4] + d.z * m8.m[5];
    PORT_TEMP0(V3, dir);
    dir = r;
    PORT_TEMP0(V3, sq);
    sq.x = dir.x * dir.x; sq.y = dir.y * dir.y; sq.z = dir.z * dir.z;
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    float lenc = len;
    unsigned lb = *(unsigned*)&lenc;
    PORT_TEMP0(V3, s);
    bool ok = ((lb >> 23) & 0xff) != 0;
    if (ok) {
        float inv = lbl_80380864[0] / len;
        V3 nn;
        nn.x = dir.x * inv; nn.z = dir.z * inv; nn.y = dir.y * inv;
        dir = nn;
    }
    if (!ok) {
        dir.x = lbl_80380868[0];
        dir.z = lbl_80380864[0];
        dir.y = lbl_80380868[0];
        s.x = lbl_80380868[0]; s.z = lbl_80380868[0]; s.y = lbl_80380864[0];
    } else if (!OLe(dir.x, lbl_8038086C[0])) {
        dir.x = lbl_80380864[0];
        dir.z = lbl_80380868[0];
        dir.y = lbl_80380868[0];
        s.x = lbl_80380868[0]; s.z = lbl_80380868[0]; s.y = lbl_80380864[0];
    } else if (!OGe(dir.x, lbl_80380870[0])) {
        dir.x = lbl_80380874[0];
        dir.z = lbl_80380868[0];
        dir.y = lbl_80380868[0];
        s.x = lbl_80380868[0]; s.z = lbl_80380868[0]; s.y = lbl_80380864[0];
    } else {
        float ny = -dir.y;
        float z2 = dir.z * dir.z;
        float y2 = ny * ny;
        s.z = ny;
        PORT_TEMP0(V3, q);
        q.y = z2; q.z = y2;
        s.y = dir.z;
        q.x = lbl_80380868[0];
        s.x = lbl_80380868[0];
        float l2 = fn_8018CF54(q.y + q.z);
        float i2 = lbl_80380864[0] / l2;
        V3 nn;
        nn.x = s.x * i2; nn.z = s.z * i2; nn.y = s.y * i2;
        s = nn;
    }
    V3 t;
    t.x = s.y * dir.z - dir.y * s.z;
    t.z = s.x * dir.y - dir.x * s.y;
    t.y = dir.x * s.z - s.x * dir.z;
    PORT_TEMP0(M33, Fm);
    Fm.m[0] = t.x; Fm.m[1] = t.y; Fm.m[2] = t.z;
    Fm.m[3] = s.x; Fm.m[4] = s.y; Fm.m[5] = s.z;
    Fm.m[6] = dir.x; Fm.m[7] = dir.y; Fm.m[8] = dir.z;
    n = F(char*, p, 0xc) + i * 0x34;
    PORT_TEMP0(M33, O);
    Mul(O, Fm.m, (F32*)(n + 4));
    for (int k = 0; k < 9; k++) out[k] = O.m[k];
}
