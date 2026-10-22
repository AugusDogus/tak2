// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80405750=0xfffffffc
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80406410=0x3f59999a
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00010000
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00020000,a7+4=0x3f000000
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00020000,a7+4=0xbf000000
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00020000
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80405750=0xfffffffc
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80405750=0x91800000,0x91800030=0x91900000,0x91800010=0xffffffff,0x91800008=0x100000
#include "port/types.h"
#include "game/fcmp.h"
#include "math/vec.h"
#include "game/segquery.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018C24C(float, float);   // atan2f
void fn_8002E9AC(void*, int);      // query dtor
void fn_8021D378(void* mgr, void* node, void* pool, void* query);   // in a4=36
void fn_802EE2AC(char*, char*, float, float, float, float, float);   // add a lens-flare sprite
extern F32 lbl_8038A208[], lbl_8038A20C[], lbl_8038A210[], lbl_8038A214[], lbl_8038A218[], lbl_8038A21C[], lbl_8038A220[], lbl_8038A224[];
extern F32 lbl_80406404[], lbl_80406408[], lbl_8040640C[], lbl_80406410[], lbl_80406F68[];
}
struct V4 { F32 x, y, z, w; };
struct V3 { F32 x, y, z; };

// Lens flare source test: projects the light desc (position +0, flags +0x20, size +0x1c) with the camera matrix m, and when it is
// inside the frustum and close enough casts a segment from the eye (v27) to the light; if nothing is in the way a sprite is
// queued at ctx+0x1c+4*count. vec6 is the view direction used by flag 1 (facing test); flag 2 adds a screen-angle.
extern "C" void fn_802ECE70(char* ctx, F32* m, int unused, F32* vec6, S32* count, F32* v27, char* desc) {
    PORT_TEMP0(V4, c);
    {
        float vx = F(float, desc, 0), vy = F(float, desc, 4), vz = F(float, desc, 8);
        c.z = vz * m[10] + (vx * m[2] + vy * m[6]) + m[14];
        c.x = vz * m[8] + (vx * m[0] + vy * m[4]) + m[12];
        c.y = vz * m[9] + (vx * m[1] + vy * m[5]) + m[13];
        c.w = vz * m[11] + (vx * m[3] + vy * m[7]) + m[15];
    }
    float sx = 0, sy = 0, w = 0;
    bool in = false;
    float zero = lbl_8038A208[0];
    if (!OLt(c.z, zero) && !OGt(c.z, c.w) && !OLt(c.x, -c.w) && !OGt(c.x, c.w) && !OLt(c.y, -c.w) && OLe(c.y, c.w)) {
        float inv = lbl_8038A20C[0] / c.w;
        float half = lbl_8038A210[0];
        sx = c.x * inv * half + half;
        sy = c.y * inv * lbl_8038A214[0] + half;
        w = c.w;
        in = true;
    }
    if (!in) return;
    if (OGt(w, lbl_8040640C[0] * lbl_8038A218[0])) return;
    unsigned short fl = F(unsigned short, desc, 0x20);
    float size = F(float, desc, 0x1c);
    if (fl & 1) {
        PORT_TEMP0(V3, face);
        face.z = F(float, desc, 0x14) * vec6[2];
        face.y = F(float, desc, 0x10) * vec6[1];
        face.x = F(float, desc, 0xc) * vec6[0];
        float dp = face.x + face.y + face.z;
        if (OGt(dp, lbl_8038A208[0])) return;
        size = size * -dp;
    }
    float fade = lbl_8038A20C[0] - (w - lbl_80406408[0]) * lbl_80406410[0];
    size = size * fade;
    if (OLt(size, lbl_8038A21C[0])) return;
    float lo = F(float, desc, 0x1c) * lbl_8038A220[0];
    if (!OGe(size, lo)) size = lo;
    float ang;
    if (fl & 2) {
        float h = lbl_8038A210[0];
        float zero2 = lbl_8038A208[0];
        float dx = sx - h;
        float dy = sy - h;
        if (dx == zero2) {
            if (dy == zero2) ang = zero2;
            else if (!OLe(dy, zero2)) ang = lbl_80406F68[0] * h;
            else ang = -lbl_80406F68[0] * h;
        } else {
            ang = fn_8018C24C(dy, dx);
        }
    } else {
        ang = lbl_8038A208[0];
    }
    PORT_TEMP0(RayQuery, rq);
    SegQueryInitBase(&rq, lbl_8038A208[0], lbl_8038A20C[0]);
    char* R = (char*)&rq + 0x5c;
    PORT_TEMP0(V3, dir);
    dir.x = F(float, desc, 0) - v27[0];
    dir.y = F(float, desc, 4) - v27[1];
    dir.z = F(float, desc, 8) - v27[2];
    F(unsigned, R, 0x1c) = RqIns(F(unsigned, R, 0x1c), lbl_80406FCC, lbl_80406FD8);
    F(int, R, 0x04) = *(S32*)&v27[0];
    F(int, R, 0x08) = *(S32*)&v27[1];
    F(int, R, 0x0c) = *(S32*)&v27[2];
    F(V3, R, 0x10) = dir;
    F(float, R, 0x24) = lbl_8038A224[0];
    SegPoolReset();
    char* hit = SegQueryCast(&rq);
    if (hit) {
        fn_8002E9AC(&rq, 2);
        return;
    }
    int k = *count;
    *count = k + 1;
    fn_802EE2AC(ctx + k * 4 + 0x1c, desc + 0x18, sx, sy, size, lbl_80406404[0], ang);
    fn_8002E9AC(&rq, 2);
}
