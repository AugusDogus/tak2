#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=2
// ppcdiff-sweep: prange=0x9210001c:0:63 PPC_POKE=a1+0x18=0x92100000,a1+0x1c=0x92100400 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-sweep: prange=0x9210001c:0:63 PPC_POKE=a1+0x18=0x92100000,a1+0x1c=0x92100400 PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern U32 lbl_80406FD0, lbl_80406FB4, lbl_80406FB8, lbl_80406FD4, lbl_80406FBC, lbl_80406FD8;
float fn_8018CF54(float);
}

// Does t pass the range test selected by `mode` against [lo, hi]? mode 0 never, 1: t >= lo, 2: t <= hi, else both.
static inline int Pass(unsigned mode, float t, float lo, float hi) {
    if (mode == 0) return 0;
    if (mode == 1) return OGe(t, lo);
    if (mode == 2) return OLe(t, hi);
    if (OLt(t, lo)) return 0;
    return OLe(t, hi);
}

// Point d.origin + d.dir * t stored at p+0x74 (d is the segment record at p+0x18).
static inline void SetPoint(char* p, char* d, float t) {
    float x = F(float, d, 0x10) * t, y = F(float, d, 0x14) * t, z = F(float, d, 0x18) * t;
    F(float, p, 0x74) = F(float, d, 4) + x;
    F(float, p, 0x78) = F(float, d, 8) + y;
    F(float, p, 0x7c) = F(float, d, 0xc) + z;
}

// Normal at the contact point and registration in the segment's list.
static inline void Finish(char* p) {
    char* e = F(char*, p, 0x1c);
    float inv = 1.0f / F(float, e, 0x10);
    float nx = (F(float, p, 0x74) - F(float, e, 4)) * inv;
    float ny = (F(float, p, 0x78) - F(float, e, 8)) * inv;
    float nz = (F(float, p, 0x7c) - F(float, e, 0xc)) * inv;
    F(float, p, 0x80) = nx;
    F(float, p, 0x84) = ny;
    F(float, p, 0x88) = nz;
    F(int, p, 0x68) = 1;
    char* d = F(char*, p, 0x18);
    int old = F(int, d, 0x2c);
    F(char*, d, 0x2c) = p;
    F(int, p, 0x6c) = old;
}

static inline void Reset(char* p) {
    F(int, p, 0x2c) = 0;
    F(int, p, 0x24) = 0;
    F(int, p, 0x28) = 0;
}

// Segment (p+0x18) against sphere (p+0x1c): solves the two entry/exit parameters (p+0x30 / p+0x34), clips them with the
// segment's parameter window d[0x20]..d[0x24] under the mode flags in d[0x1c], tightens the window and, when a bound moved,
// records the contact point (p+0x74) and normal (p+0x80) and links the record into d[0x2c].
extern "C" void fn_8022615C(char* p) {
    char* d = F(char*, p, 0x18);
    char* e = F(char*, p, 0x1c);
    F(unsigned, p, 0x20) = F(unsigned, p, 0x20) | 1;
    // dot products through Vec3f temporaries (products rounded, then summed), as the original; disc = fma(b, b, R*R) - a*c
    Vec3f r(F(float, d, 4) - F(float, e, 4), F(float, d, 8) - F(float, e, 8), F(float, d, 0xc) - F(float, e, 0xc));
    Vec3f D(F(float, d, 0x10), F(float, d, 0x14), F(float, d, 0x18));
    float a = (D * D).Ref().Sum();
    float R = F(float, e, 0x10);
    float b = (r * D).Ref().Sum();
    float c = (r * r).Ref().Sum();
    float bb = b * b + R * R;
    float ac = a * c;
    float disc = bb - ac;
    if (OLt(disc, 0.0f)) { Reset(p); return; }
    float sq = fn_8018CF54(disc);
    F(float, p, 0x34) = -sq - b;
    F(float, p, 0x30) = sq - b;
    if (IsZero(a, F(float, p, 0x30))) { Reset(p); return; }
    F(float, p, 0x30) = F(float, p, 0x30) / a;
    if (IsZero(a, F(float, p, 0x34))) { Reset(p); return; }
    F(float, p, 0x34) = F(float, p, 0x34) / a;
    float lo = F(float, p, 0x30), hi = F(float, p, 0x34);
    if (!OLe(lo, hi)) { float t = lo; lo = hi; hi = t; }
    d = F(char*, p, 0x18);
    unsigned mode = F(unsigned, d, 0x1c) & lbl_80406FD0;
    int ok;
    if (mode == 0) ok = 0;
    else if (mode == 1) ok = OGe(hi, F(float, d, 0x20));
    else if (mode == 2) ok = OLe(lo, F(float, d, 0x24));
    else {
        float wl = F(float, d, 0x20), wh = F(float, d, 0x24);
        if (OLt(hi, wl)) ok = 0;
        else if (OGt(lo, wh)) ok = 0;
        else ok = OLe(wl, wh);
    }
    if (!ok) { Reset(p); return; }
    F(int, p, 0x24) = 1;
    d = F(char*, p, 0x18);
    int r8 = 0;
    if ((F(unsigned, d, 0x1c) & lbl_80406FB4) != 0)
        r8 = Pass(F(unsigned, d, 0x1c) & lbl_80406FD0, F(float, p, 0x30), F(float, d, 0x20), F(float, d, 0x24));
    F(int, p, 0x28) = r8;
    d = F(char*, p, 0x18);
    r8 = 0;
    if ((F(unsigned, d, 0x1c) & lbl_80406FB8) != 0)
        r8 = Pass(F(unsigned, d, 0x1c) & lbl_80406FD0, F(float, p, 0x34), F(float, d, 0x20), F(float, d, 0x24));
    F(int, p, 0x2c) = r8;
    d = F(char*, p, 0x18);
    unsigned m2 = F(unsigned, d, 0x1c) & lbl_80406FD8;
    if (m2 == 0x10) {
        F(float, p, 0x70) = F(float, d, 0x24);
        if (F(int, p, 0x28) != 0) {
            float t = F(float, p, 0x30);
            if (!OGe(t, F(float, d, 0x24))) {
                F(float, d, 0x24) = t;
                SetPoint(p, F(char*, p, 0x18), F(float, p, 0x30));
                Finish(p);
            }
            return;
        }
        if (r8 != 0) {
            float t = F(float, p, 0x34);
            if (!OGe(t, F(float, d, 0x24))) {
                F(float, d, 0x24) = t;
                SetPoint(p, F(char*, p, 0x18), F(float, p, 0x34));
                Finish(p);
                return;
            }
        }
        d = F(char*, p, 0x18);
        if ((F(unsigned, d, 0x1c) & lbl_80406FD4) != lbl_80406FBC) return;
        float w = F(float, d, 0x20);
        if (!OGe(w, F(float, d, 0x24))) {
            F(float, d, 0x24) = w;
            SetPoint(p, F(char*, p, 0x18), F(float, F(char*, p, 0x18), 0x20));
            Finish(p);
        }
        return;
    }
    if (m2 == 0x20) {
        F(float, p, 0x70) = F(float, d, 0x20);
        if (F(int, p, 0x28) != 0) {
            float t = F(float, p, 0x30);
            if (!OLe(t, F(float, d, 0x20))) {
                F(float, d, 0x20) = t;
                SetPoint(p, F(char*, p, 0x18), F(float, p, 0x30));
                Finish(p);
            }
            return;
        }
        if (F(int, p, 0x2c) != 0) {
            float t = F(float, p, 0x34);
            if (!OLe(t, F(float, d, 0x20))) {
                F(float, d, 0x20) = t;
                SetPoint(p, F(char*, p, 0x18), F(float, p, 0x34));
                Finish(p);
                return;
            }
        }
        d = F(char*, p, 0x18);
        if ((F(unsigned, d, 0x1c) & lbl_80406FD4) != lbl_80406FBC) return;
        float w = F(float, d, 0x24);
        if (!OLe(w, F(float, d, 0x20))) {
            F(float, d, 0x20) = w;
            SetPoint(p, F(char*, p, 0x18), F(float, F(char*, p, 0x18), 0x24));
            Finish(p);
        }
        return;
    }
    if (m2 == 0x30) {
        if (F(int, d, 0x2c) != 0) return;
        F(int, p, 0x68) = 1;
        int old = F(int, d, 0x2c);
        F(char*, d, 0x2c) = p;
        F(int, p, 0x6c) = old;
        return;
    }
    if (m2 != 0) Reset(p);
}
