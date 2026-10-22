// ppcdiff-run: PPC_ARGS=a2=0x20027 PPC_POKE=0x803C5D9C=0x300,0x803C5DA0=0xff00,a4+0=0x355
// ppcdiff-run: PPC_ARGS=a2=0x20027 PPC_POKE=0x803C5D9C=0x300,0x803C5DA0=0xff00,a4+0=0x455
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x40c=0,0x804050A0=3
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x40c=0,0x804050A0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x40c=1,a3+0x18=0x41200000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0x40a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x40000000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0xc0a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x41200000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x41200000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0x41a00000,a3+0xc=0x3f800000,a3+0x10=0,a3+0x18=0x41400000
// ppcdiff-run: PPC_ARGS=a2=0xb0015 PPC_POKE=a1+0x4a0=0x3f800000,a1+0x4a4=0,a1+0x4a8=0,a1+0x4ac=0x3f800000,a1+0x4b0=0,a1+0x4b4=0,a3+8=0x40000000,a3+0xc=0,a3+0x10=0,a3+0x18=0x40000000
// ppcdiff-run: PPC_ARGS=a2=5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
struct TypeId { S32 id, mask; };
extern "C" {
extern TypeId lbl_803C5D9C[];
extern S32 lbl_804050A0;
void fn_800AE4B4(char*, Vec3f*);         // in a2=3
float fn_8018CF54(float);                // sqrt
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Message handler of a segment-shaped hazard (s; end points s+0x4a0 and s+0x4ac). 0x20027 (touched by an object of
// class lbl_803C5D9C): fn_800AE4B4 at the object's position. 0xb0015 (sphere query: centre data+8, radius data+0x18):
// fn_800AE4B4 at the centre when the sphere reaches the segment; a hazard without s+0x40c also steps the global
// 0..3 counter lbl_804050A0.
extern "C" void fn_800AE88C(char* s, int msg, char* data, char* from)
{
    if (msg == 0x20027) {
        if ((F(S32, from, 0) & lbl_803C5D9C->mask) == lbl_803C5D9C->id)
            fn_800AE4B4(s, (Vec3f*)(from + 0x34));
        return;
    }
    if (msg != 0xb0015)
        return;
    float ax = F(F32, s, 0x4a0), ay = F(F32, s, 0x4a4), az = F(F32, s, 0x4a8);
    float dx = F(F32, s, 0x4ac) - ax, dy = F(F32, s, 0x4b0) - ay, dz = F(F32, s, 0x4b4) - az;
    float len = fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
    float cx, cy, cz;
    if (len == 0.0f) {
        cx = F(F32, s, 0x4a0);
        cy = F(F32, s, 0x4a4);
        cz = F(F32, s, 0x4a8);
    } else {
        float inv = 1.0f / len;
        float ny = Mulf(dy, inv), nz = Mulf(dz, inv), nx = Mulf(dx, inv);
        float wx = F(F32, data, 8) - F(F32, s, 0x4a0);
        float wy = F(F32, data, 0xc) - F(F32, s, 0x4a4);
        float wz = F(F32, data, 0x10) - F(F32, s, 0x4a8);
        float t = Mulf(wx, nx) + Mulf(wy, ny) + Mulf(wz, nz);
        if (!OGe(t, 0.0f)) {
            cx = F(F32, s, 0x4a0);
            cy = F(F32, s, 0x4a4);
            cz = F(F32, s, 0x4a8);
        } else if (!OLe(t, len)) {
            cx = F(F32, s, 0x4ac);
            cy = F(F32, s, 0x4b0);
            cz = F(F32, s, 0x4b4);
        } else {
            cx = F(F32, s, 0x4a0) + Mulf(nx, t);
            cy = F(F32, s, 0x4a4) + Mulf(ny, t);
            cz = F(F32, s, 0x4a8) + Mulf(nz, t);
        }
    }
    float ex = F(F32, data, 8) - cx, ey = F(F32, data, 0xc) - cy, ez = F(F32, data, 0x10) - cz;
    float r = F(F32, data, 0x18);
    if (!OGe(Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez), Mulf(r, r)))
        fn_800AE4B4(s, (Vec3f*)(data + 8));
    if (F(S32, s, 0x40c) == 0) {
        S32 n = lbl_804050A0 + 1;
        lbl_804050A0 = n;
        if (n > 3)
            lbl_804050A0 = 0;
    }
}
