#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+8=3
// ppcdiff-run: PPC_POKE=a1+8=3 PPC_ARGS=a3=0
// ppcdiff-run: PPC_POKE=a1+8=4 PPC_ARGS=a3=3
// ppcdiff-run: PPC_POKE=a1+8=5 PPC_ARGS=a3=2 PPC_FEWVALS=3
#include "game/fcmp.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern unsigned lbl_80407054, lbl_80407058;
extern F32 lbl_80380A18[], lbl_80380A1C[], lbl_80380A20[], lbl_80380A24[];
}
struct V3 { F32 x, y, z; };

// A point (and the previous/next record) is "free" for projection when it is not marked (+M58) and marked (+M54)... see callers:
// returns true when the record's flags make the projection onto its neighbour segment unavailable.
static inline bool Fixed(unsigned f) { return (f & lbl_80407058) == 0 && (f & lbl_80407054) != 0; }

static inline float Proj(const V3& d, const V3& s) {
    PORT_TEMP0(V3, pr);
    PORT_TEMP0(V3, sq);
    pr.x = d.x * s.x; pr.z = d.z * s.z; pr.y = d.y * s.y;
    sq.x = s.x * s.x; sq.y = s.y * s.y; sq.z = s.z * s.z;
    float dot = pr.x + pr.y + pr.z;
    float den = sq.x + sq.y + sq.z;
    return dot / den - lbl_80380A1C[0];
}

// Rope relaxation step: projects the point P onto the segments next to joint idx of the chain (joints at t+0xc, 0x34 bytes: end
// point +0x28, next end +0x5c; constraint records at t+0x3c, 0x6c bytes: flags +4), moves the joint so that P lies on the curve
// through its neighbours, then relaxes the following links toward their rest length (t[0x18]). *io is the lowest touched joint.
// Returns 0 when P is outside the chain.
extern "C" int fn_8024EE5C(char* t, F32* P, int idx, S32* io) {
    float t1, t2;
    PORT_TEMP0(V3, d1);
    PORT_TEMP0(V3, sv);
    PORT_TEMP0(V3, d1b);
    PORT_TEMP0(V3, s2);
    int last;
    bool skip1 = (idx == 0) || Fixed(F(unsigned, F(char*, t, 0x3c), (idx - 1) * 0x6c + 4));
    if (!skip1) {
        char* n = F(char*, t, 0xc) + idx * 0x34;
        PORT_TEMP0(V3, a);
        a.x = P[0] - F(float, n, -0xc); a.z = P[2] - F(float, n, -4); a.y = P[1] - F(float, n, -8);
        d1 = a;
        PORT_TEMP0(V3, b);
        b.x = F(float, n, 0x28) - F(float, n, -0xc); b.z = F(float, n, 0x30) - F(float, n, -4); b.y = F(float, n, 0x2c) - F(float, n, -8);
        sv = b;
        t1 = Proj(d1, sv);
        if (idx == F(int, t, 8) - 1 && OGt(t1, lbl_80380A1C[0])) return 0;
    } else {
        t1 = lbl_80380A18[0];
    }
    if (idx == F(int, t, 8) - 1) {
        t2 = lbl_80380A20[0];
    } else if (Fixed(F(unsigned, F(char*, t, 0x3c), (idx + 1) * 0x6c + 4))) {
        t2 = lbl_80380A20[0];
    } else {
        char* n = F(char*, t, 0xc) + idx * 0x34;
        PORT_TEMP0(V3, a);
        a.x = P[0] - F(float, n, 0x28); a.z = P[2] - F(float, n, 0x30); a.y = P[1] - F(float, n, 0x2c);
        d1b = a;
        PORT_TEMP0(V3, b);
        b.x = F(float, n, 0x5c) - F(float, n, 0x28); b.z = F(float, n, 0x64) - F(float, n, 0x30); b.y = F(float, n, 0x60) - F(float, n, 0x2c);
        s2 = b;
        t2 = Proj(d1b, s2);
        if (idx == 0 && !OGe(t2, lbl_80380A24[0])) return 0;
    }
    float half = lbl_80380A1C[0];
    float a1 = t1 < 0 ? -t1 : t1;
    float a2 = t2 < 0 ? -t2 : t2;
    if (!OLe(a1, half) && !OLe(a2, half)) {
        F(float, F(char*, t, 0xc) + idx * 0x34, 0x28) = P[0];
        F(float, F(char*, t, 0xc) + idx * 0x34, 0x30) = P[2];
        F(float, F(char*, t, 0xc) + idx * 0x34, 0x2c) = P[1];
    } else {
        PORT_TEMP0(V3, v48);
        float f6;
        if (!OGe(a1, a2)) {
            float f7 = t1 + t1;
            f6 = t1 - half;
            float f11 = (f6 + f6) * (t1 + lbl_80380A18[0]);
            PORT_TEMP0(V3, v68);
            PORT_TEMP0(V3, v78);
            v68.x = d1.x * f7; v68.z = d1.z * f7; v68.y = d1.y * f7;
            v78.x = sv.x * f11; v78.y = sv.y * f11; v78.z = sv.z * f11;
            PORT_TEMP0(V3, v58);
            v58.x = v68.x - v78.x; v58.y = v68.y - v78.y; v58.z = v68.z - v78.z;
            v48 = v58;
            idx = idx - 1;
        } else {
            float f7 = t2 + t2;
            f6 = t2 - half;
            float f12 = (f6 + f6) * (t2 + lbl_80380A18[0]);
            PORT_TEMP0(V3, v68);
            PORT_TEMP0(V3, v88);
            v68.x = d1b.x * f7; v68.z = d1b.z * f7; v68.y = d1b.y * f7;
            v88.x = s2.x * f12; v88.y = s2.y * f12; v88.z = s2.z * f12;
            PORT_TEMP0(V3, v58);
            v58.x = v68.x - v88.x; v58.y = v68.y - v88.y; v58.z = v68.z - v88.z;
            v48 = v58;
        }
        PORT_TEMP0(V3, tmp);
        tmp.x = v48.x * f6; tmp.y = v48.y * f6; tmp.z = v48.z * f6;
        PORT_TEMP0(V3, c);
        c.x = P[0] - tmp.x; c.z = P[2] - tmp.z; c.y = P[1] - tmp.y;
        char* rec = F(char*, t, 0xc) + idx * 0x34;
        F(V3, rec, 0x5c) = c;
        rec = F(char*, t, 0xc) + idx * 0x34;
        PORT_TEMP0(V3, bb);
        bb.x = F(float, rec, 0x5c) - v48.x; bb.y = F(float, rec, 0x60) - v48.y; bb.z = F(float, rec, 0x64) - v48.z;
        F(V3, rec, 0x28) = bb;
    }
    if (idx < *io) *io = idx;
    if (*io <= 0) *io = 1;
    float k2 = F(float, t, 0x18) * F(float, t, 0x18);
    for (int i = *io; i < F(int, t, 8); i++) {
        char* seg = F(char*, t, 0xc) + i * 0x34;
        char* rc = F(char*, t, 0x3c) + i * 0x6c;
        PORT_TEMP0(V3, d);
        d.x = F(float, seg, 0x28) - F(float, seg, -0xc);
        d.z = F(float, seg, 0x30) - F(float, seg, -4);
        d.y = F(float, seg, 0x2c) - F(float, seg, -8);
        PORT_TEMP0(V3, sq);
        sq.x = d.x * d.x; sq.y = d.y * d.y; sq.z = d.z * d.z;
        float dd = sq.x + sq.y + sq.z;
        float f11 = k2 * F(float, rc, 0);
        float w = F(float, rc, -0x14) + F(float, rc, 0x58);
        float num = (dd + f11) * w;
        float den = dd - f11;
        if (IsZero(num, den)) continue;
        float r = den / num;
        PORT_TEMP0(V3, v68);
        v68.z = d.z * r; v68.x = d.x * r; v68.y = d.y * r;
        PORT_TEMP0(V3, v48b);
        v48b = v68;
        float wa = F(float, rc, -0x14);
        PORT_TEMP0(V3, m1);
        m1.x = v48b.x * wa; m1.y = v48b.y * wa; m1.z = v48b.z * wa;
        char* segp = F(char*, t, 0xc) + i * 0x34;
        PORT_TEMP0(V3, na);
        na.x = F(float, segp, -0xc) + m1.x; na.y = F(float, segp, -8) + m1.y; na.z = F(float, segp, -4) + m1.z;
        F(V3, segp, -0xc) = na;
        float wb = F(float, F(char*, t, 0x3c) + i * 0x6c, 0x58);
        PORT_TEMP0(V3, m2);
        m2.x = v48b.x * wb; m2.y = v48b.y * wb; m2.z = v48b.z * wb;
        char* segq = F(char*, t, 0xc) + i * 0x34;
        PORT_TEMP0(V3, nb);
        nb.x = F(float, segq, 0x28) - m2.x; nb.y = F(float, segq, 0x2c) - m2.y; nb.z = F(float, segq, 0x30) - m2.z;
        F(V3, segq, 0x28) = nb;
    }
    *io = *io - 1;
    return 1;
}
