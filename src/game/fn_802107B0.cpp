#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=0
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=1
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=4
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=7
#include "game/fcmp.h"
#include "math/vec.h"
#include "game/segquery.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
void fn_8020D3A0(F32* m, F32* dir, int, int, int);   // out a1=9
void fn_8002E9AC(void*, int);      // query dtor
void fn_8021D378(void* mgr, void* node, void* pool, void* query);   // in a4=36
extern F32 lbl_8037EF18[], lbl_8037EF1C[], lbl_8037EF20[], lbl_803A9390[];
extern U32 lbl_80406FC8;
}
struct V3 { F32 x, y, z; };
struct M33 { F32 m[9]; };

// Averaged probe of the surroundings of the segment a->b: casts the 8 directions dirs[0..7] (rotated into the frame of the
// segment) from the point b - dir*len(lbl_803A9390); every hit adds the hit point (or, for the other hit kinds, the default
// offset -dir*len) to the sum, and the result is half the sum.
extern "C" Vec3f fn_802107B0(F32* dirs, F32* b, F32* a) {
    PORT_TEMP0(V3, d);
    PORT_TEMP0(V3, sq);
    d.x = b[0] - a[0];
    d.y = b[1] - a[1];
    d.z = b[2] - a[2];
    sq.x = d.x * d.x; sq.y = d.y * d.y; sq.z = d.z * d.z;
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    float one = lbl_8037EF18[0];
    float inv = one / len;
    PORT_TEMP0(V3, dn);
    dn.x = d.x * inv; dn.z = d.z * inv; dn.y = d.y * inv;
    PORT_TEMP0(M33, M);
    fn_8020D3A0(M.m, &dn.x, 2, 1, 1);
    float L = lbl_803A9390[0];
    PORT_TEMP0(V3, off);
    PORT_TEMP0(V3, P);
    float ex = -dn.x * L, ey = -dn.y * L, ez = -dn.z * L;
    P.x = ex + b[0]; P.y = ey + b[1]; P.z = ez + b[2];
    off.x = ex; off.y = ey; off.z = ez;
    PORT_TEMP0(V3, acc);
    float zero = lbl_8037EF1C[0];
    acc.x = zero; acc.y = zero; acc.z = zero;
    SegPoolReset();
    PORT_TEMP0(RayQuery, rq);
    SegQueryInitBase(&rq, zero, one);
    char* R = (char*)&rq + 0x5c;
    F(unsigned, R, 0x1c) = RqIns(F(unsigned, R, 0x1c), lbl_80406FC4, lbl_80406FD8);
    F(int, &rq, 0x14) = lbl_80405BF4;
    F(V3, R, 0x04) = P;
    for (char* e = (char*)dirs; e <= (char*)dirs + 0x54; e += 0xc) {
        float ex2 = F(float, e, 0), ey2 = F(float, e, 4), ez2 = F(float, e, 8);
        PORT_TEMP0(V3, w);
        w.x = ez2 * M.m[6] + (ex2 * M.m[0] + ey2 * M.m[3]);
        w.y = ez2 * M.m[7] + (ex2 * M.m[1] + ey2 * M.m[4]);
        w.z = ez2 * M.m[8] + (ex2 * M.m[2] + ey2 * M.m[5]);
        F(V3, R, 0x10) = w;
        char* hit = SegQueryCast(&rq);
        if (hit) {
            unsigned k = F(unsigned, R, 0x1c) & lbl_80406FD8;
            if (k == lbl_80406FC4 || k == lbl_80406FC8) {
                char* sh = F(char*, R, 0x2c);
                int ty = F(int, sh, 0x14);
                char* a2 = 0;
                if (ty == 1) a2 = sh + 0x7c;
                else if (ty == 4) a2 = sh + 0x64;
                else if (ty == 0) {
                    char* q = sh + 0x34;
                    if (F(int, sh, 0x34) == 0) q = 0;
                    a2 = q + 4;
                }
                if (a2) {
                    off.x = F(float, a2, 0);
                    off.y = F(float, a2, 4);
                    off.z = F(float, a2, 8);
                }
            }
            V3 s;
            s.x = acc.x + off.x; s.y = acc.y + off.y; s.z = acc.z + off.z;
            acc = s;
        }
    }
    float half = lbl_8037EF20[0];
    PORT_TEMP0(V3, h);
    h.y = acc.y * half; h.z = acc.z * half; h.x = acc.x * half;
    fn_8002E9AC(&rq, 2);
    return Vec3f(h.x, h.y, h.z);
}
