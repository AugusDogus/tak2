#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern const float lbl_8035FB44[], lbl_8035FB48[], lbl_8035FB4C[], lbl_8035FB50[], lbl_8035FB54[], lbl_8035FB58[];
extern char lbl_803C5E5C[], lbl_803C5DFC[], lbl_803C5D1C[], lbl_803D5340[];
void fn_801CA81C(char*, int, F32*, char*, char*);   // in a3=6 out a3=6
void fn_800F647C(Vec3f*, float, float, F32*);        // out a2=1 (integer arguments only: the F32* is the second)
float fn_8018C24C(float, float);
}
struct MT { S32 val, mask; };
static inline bool Hit(int m, char* t) { return (m & ((MT*)t)->mask) == ((MT*)t)->val; }
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float y, float x) {
    float z = lbl_8035FB48[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8035FB58[0];
        return -lbl_80406F68 * lbl_8035FB58[0];
    }
    return fn_8018C24C(y, x);
}
static inline float Heading(float a) {
    if (a > lbl_8035FB50[0] || !(a >= lbl_8035FB54[0])) a = lbl_8035FB48[0];
    return WrapPi(a);
}

// Pick the best target among the objects of this actor's list (count this+0x637c, array this+0x6378) whose type
// matches the {value, mask} pair tm and (when kind >= 0) whose kind field equals it: within `range` (squared
// compare of the horizontal distance), `ang` of the heading (this+0x36c), `height` vertically. Score = 2 d^2 + |angle|;
// the winner is stored in *out, its bearing at this+0x64b8 and its position at this+0x64bc. With xf the object's
// attach point (queried through message 0x60) is used instead of its origin. Returns whether anything was found.
extern "C" int fn_801169A4(char* t, char* tm, float range, float ang, float height, int kind, GP(char)* out, int xf) {
    int n = F(int, t, 0x637c);
    if (n == 0) return 0;
    Vec3f pos = F(Vec3f, t, 0x34);
    float r2 = range * range;
    float best = lbl_8035FB44[0];
    int found = 0;
    for (int i = 0; i < n; i++) {
        char* o = F(GP(char)*, t, 0x6378)[i];
        int ot = F(int, o, 0);
        if (!Hit(ot, tm)) continue;
        if (kind >= 0) {
            int v;
            if (Hit(ot, lbl_803C5E5C)) v = F(int, o, 0x5d4);
            else if (Hit(ot, lbl_803C5DFC)) v = F(int, o, 0x4ec);
            else if (Hit(ot, lbl_803C5D1C)) v = F(int, o, 0x1fc);
            else goto accept;
            if (v != kind) continue;
        }
    accept:
        Vec3f ap = F(Vec3f, o, 0x34);
        if (xf != 0) {
            Vec3f w = Vec3f(lbl_8035FB48[0], lbl_8035FB48[0], lbl_8035FB4C[0]);
            Vec3f tt = w * F(Mtx33, t, 0x40);
            Vec3f pp = F(Vec3f, t, 0x34) + tt;
            float buf[6];
            buf[0] = pp.x; buf[1] = pp.y; buf[2] = pp.z;
            buf[3] = lbl_8035FB48[0]; buf[4] = lbl_8035FB48[0]; buf[5] = lbl_8035FB48[0];
            fn_801CA81C(lbl_803D5340, 0x60, buf, t, o);
            Vec3f rv = Vec3f(buf[3], buf[4], buf[5]);
            Vec3f q = rv * F(Mtx33, o, 0x40);
            Vec3f sum = ap + q;
            ap = sum;
        }
        float h = Heading(F(float, t, 0x36c));
        Vec3f d = pos - ap;
        float dd = d.x * d.x + d.z * d.z;
        if (!(fabsf(d.y) < height)) continue;
        if (!(dd < r2)) continue;
        float bearing;
        fn_800F647C(&pos, ap.x, ap.z, &bearing);
        bearing = bearing * lbl_80406F88;
        float rel = Heading(bearing - h);
        if (!(fabsf(rel) < ang)) continue;
        if (Hit(F(int, o, 0), lbl_803C5E5C)) {
            if ((F(unsigned, F(char*, o, 0x5dc), 8) & 0x800) != 0) {
                if (F(float, o, 0x58c) > lbl_8035FB48[0]) continue;
            }
            F(unsigned, o, 0x10c) |= 0x10000;
        }
        float score = dd + dd + fabsf(rel);
        if (found != 0 && !(score < best)) continue;
        best = score;
        found = 1;
        if (out) *out = o;
        if (Hit(F(int, o, 0), lbl_803C5DFC) && (F(unsigned, F(char*, o, 0x4f4), 4) & 2) != 0) {
            Vec3f fw = Vec3f(F(float, o, 0x58), F(float, o, 0x5c), F(float, o, 0x60));
            Vec3f fc = fw;
            F(float, t, 0x64b8) = Heading(Atan2(-fc.x, -fc.z));
        } else {
            F(float, t, 0x64b8) = bearing;
        }
        F(Vec3f, t, 0x64bc) = ap;
    }
    return found;
}
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=2,a5=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=5,a5=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5,0x92640008=0x800,0x9261058c=0x3f800000 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0,a4=0
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0,f2=0.1
// ppcdiff-run: PPC_POKE=a1+0x637c=3,a1+0x6378=0x92600000,0x92600000=0x92610000,0x92600004=0x92620000,0x92600008=0x92630000,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0x36c=0,0x92700000=0x1000,0x92700004=0xf000,0x803C5E5C=0x1100,0x803C5E60=0xff00,0x803C5DFC=0x1200,0x803C5E00=0xff00,0x803C5D1C=0x1300,0x803C5D20=0xff00,0x92610000=0x1155,0x92610034=0,0x92610038=0,0x9261003c=0x40000000,0x926105d4=2,0x926105dc=0x92640000,0x92640008=0,0x92620000=0x1255,0x92620034=0x3f800000,0x92620038=0,0x9262003c=0x40400000,0x926204ec=2,0x926204f4=0x92650000,0x92650004=2,0x92630000=0x1355,0x92630034=0,0x92630038=0,0x9263003c=0x40800000,0x926301fc=5 PPC_ARGS=a2=0x92700000,a4=0x92900000,f1=10.0,f2=3.0,f3=5.0,a3=-1,a5=0,f3=0.1
// ppcdiff-run: PPC_POKE=a1+0x637c=0
