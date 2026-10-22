#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/segquery.h"
extern "C" {
// gptr=lbl_80405750 gptr=lbl_80405948 gptr=lbl_804060DC
extern F32 lbl_8037CD98[], lbl_8037CD9C[], lbl_8037CDA0[], lbl_8037CDA4[], lbl_8037CDA8[];   // 1000, 1, 0, 0.1, 0.25
extern GP(char) lbl_80405948;               // world A
extern GP(char) lbl_804060DC;               // world B
int fn_802DD678(char* world, F32* seg, F32* out, int);          // segment query against world A   in a2=6 out a3=3
int fn_802FC184(char* world, F32* seg, F32* out, int);          // segment query against world B   in a2=6 out a3=3
void fn_8002E9AC(void* query, int flags);
}

struct Seg { Vec3f lo, hi; };

// Vertical ground/water probe for the object o: casts a segment from 1000 above o down to the floor level
// stored in o->0x80+0x64 (two world queries); the hit height gives a depth fraction (+0x58c). When it is
// exactly 1 a second, short query (start 0.1 above o, length from the hit height) checks for a surface
// and clears the fraction. Returns the depth ratio  -o[0x534] * frac / o[0x590]  (0 when frac <= 0).
extern "C" float fn_801F85D8(char* o) {
    Vec3f a = F(Vec3f, o, 0x34);
    Vec3f b = a;
    PORT_TEMP0(F32, hit[4]);   // passed by address to guest code (guest stack on the host)
    PORT_TEMP0(Seg, sg);
    F32* seg = (F32*)&sg;
    b.y = F(float, F(char*, o, 0x80), 0x64);
    a.y = a.y + lbl_8037CD98[0];
    sg.lo = b;
    sg.hi = a;
    float frac;
    if (fn_802DD678(lbl_80405948, seg, hit, 0) != 0 || fn_802FC184(lbl_804060DC, seg, hit, 0) != -1) {
        char* r = F(char*, o, 0x80);
        float top = F(float, r, 0x70);
        if (hit[1] < top) frac = lbl_8037CD9C[0] - (top - hit[1]) / (top - F(float, r, 0x64));
        else frac = lbl_8037CD9C[0];
    } else {
        frac = lbl_8037CDA0[0];
    }
    F(float, o, 0x58c) = frac;
    if (F(float, o, 0x58c) == lbl_8037CD9C[0]) {
        RayQuery rq;
        char* R = (char*)&rq + 0x5c;
        float zero = lbl_8037CDA0[0], one = lbl_8037CD9C[0];
        SegQueryInitBase(&rq, zero, one);
        F(int, &rq, 0x14) = lbl_80405BF4;
        F(float, R, 0x04) = F(float, o, 0x34);
        F(float, R, 0x08) = F(float, o, 0x38) + lbl_8037CDA4[0];
        F(float, R, 0x0c) = F(float, o, 0x3c);
        F(float, R, 0x10) = zero;
        F(float, R, 0x14) = one;
        F(float, R, 0x18) = zero;
        F(float, R, 0x20) = zero;
        F(float, R, 0x24) = (hit[1] - F(float, R, 0x08)) - lbl_8037CDA8[0];
        F(unsigned, R, 0x1c) = RqIns(RqIns(RqIns(F(unsigned, R, 0x1c), lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC4, lbl_80406FD8);
        SegPoolReset();
        char* n = SegQueryCast(&rq);
        if (n) F(float, o, 0x58c) = lbl_8037CDA0[0];
        fn_8002E9AC(&rq, 2);
    }
    float f = F(float, o, 0x58c);
    float res = lbl_8037CDA0[0];
    if (f > res) res = (-F(float, o, 0x534) * f) / F(float, o, 0x590);
    return res;
}
