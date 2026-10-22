#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
struct CamCtl {
    char pad[0xc];
    VS4(a)
    virtual int Mode();                  // slot 4
};
struct Next {
    char pad[4];
    VS8(a) VS8(b) VS2(c)
    virtual void Touch(char* other, int arg);   // slot 18
};
extern "C" {
extern U32 lbl_803C5D1C[2];              // type id {value, mask}
extern char lbl_803D5340[];              // message hub
void fn_801CA6EC(void*, int, void*, void*, void*);
int fn_80146D00(char*, int);            // start scripted state
void fn_8023AF58(void*, float);
char* fn_8021467C(void*, int);
float fn_8018CF54(float);                // sqrt
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline float Len(float x, float y, float z) { return fn_8018CF54(Mulf(x, x) + Mulf(y, y) + Mulf(z, z)); }
// Player touches an object. A mount of type 0xc2 (unless the player is already in state 2) starts the approach: the
// mount point is 13 units behind the mount's attach point (+0x27c) along its forward axis, the approach velocity
// (p+0x13b0) is 6.5 toward it, and scripted sub-state 0x15 begins. Every touch is then passed on to p+0x408.
extern "C" void fn_80114328(char* p, char* other, int arg)
{
    if ((F(U32, other, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0] && F(S32, other, 0x1fc) == 0xc2 && F(S32, p, 0x32c) != 2) {
        fn_801CA6EC(lbl_803D5340, 0x200ee, 0, p, other ? other + 0x194 : 0);
        float fx = F(F32, other, 0x58), fz = F(F32, other, 0x60), fy = F(F32, other, 0x5c);
        float inv = 1.0f / Len(fx, fy, fz);
        fx = Mulf(fx, inv);
        fz = Mulf(fz, inv);
        fy = Mulf(fy, inv);
        F(F32, p, 0x13a0) = fx;
        F(F32, p, 0x13a8) = fz;
        F(F32, p, 0x13a4) = fy;
        float bz = Mulf(F(F32, p, 0x13a8), -13.0f), by = Mulf(F(F32, p, 0x13a4), -13.0f), bx = Mulf(F(F32, p, 0x13a0), -13.0f);
        F(F32, p, 0x13a0) = bx;
        F(F32, p, 0x13a4) = by;
        F(F32, p, 0x13a8) = bz;
        float mx = F(F32, p, 0x13a0) + F(F32, other, 0x27c), my = F(F32, p, 0x13a4) + F(F32, other, 0x280), mz = F(F32, p, 0x13a8) + F(F32, other, 0x284);
        F(F32, p, 0x13a0) = mx;
        F(F32, p, 0x13a4) = my;
        F(F32, p, 0x13a8) = mz;
        float dy = F(F32, p, 0x13a4) - F(F32, p, 0x38), dz = F(F32, p, 0x13a8) - F(F32, p, 0x3c), dx = F(F32, p, 0x13a0) - F(F32, p, 0x34);
        F(F32, p, 0x13b0) = dx;
        F(F32, p, 0x13b4) = dy;
        F(F32, p, 0x13b8) = dz;
        float len = Len(F(F32, p, 0x13b0), F(F32, p, 0x13b4), F(F32, p, 0x13b8));
        if (!Tiny(len, 1.0f)) {
            float k = 1.0f / len;
            float nx = Mulf(F(F32, p, 0x13b0), k), nz = Mulf(F(F32, p, 0x13b8), k), ny = Mulf(F(F32, p, 0x13b4), k);
            F(F32, p, 0x13b8) = nz;
            F(F32, p, 0x13b0) = nx;
            F(F32, p, 0x13b4) = ny;
        }
        float vx = Mulf(F(F32, p, 0x13b0), 6.5f), vy = Mulf(F(F32, p, 0x13b4), 6.5f), vz = Mulf(F(F32, p, 0x13b8), 6.5f);
        F(F32, p, 0x13b0) = vx;
        F(F32, p, 0x13b8) = vz;
        F(F32, p, 0x13b4) = vy;
        F(S32, p, 0x13d4) = 0;
        F(F32, p, 0x38) = F(F32, p, 0x38) + 0.1f;
        fn_80146D00(p + 0x115c, 0x15);
        fn_8023AF58(p, 3.5f);
        char* cam = F(GP(char), F(GP(char), p, 0x5bc4), 0x80);
        S32 mode = cam ? ((CamCtl*)cam)->Mode() : 0;
        if (mode == 0x10)
            F(S32, fn_8021467C(F(GP(char), p, 0x5bc4) + 0x70, 0x10), 0x44) = 1;
    }
    ((Next*)F(GP(char), p, 0x408))->Touch(other, arg);
}
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=9,a2+0x1fc=1,a1+0x32c=2,a1+0x5bc4=0x92600000,0x92600080=0x92610000
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0x92610000
// ppcdiff-run: PPC_VRET=4 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=1,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0x92610000
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=9,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0
// ppcdiff-run: PPC_VRET=4 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=1,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=1,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0x92610000
// ppcdiff-run: PPC_VRET=4 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=2,a1+0x5bc4=0x92600000,0x92600080=0
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0x92610000
// ppcdiff-run: PPC_VRET=0x10 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=5 PPC_POKE=0x803C5D1C=7,0x803C5D20=0xff,a2+0=7,a2+0x1fc=0xc2,a1+0x32c=0,a1+0x5bc4=0x92600000,0x92600080=0x92610000
