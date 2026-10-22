#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
struct BoneId { U8 id; U8 pad[3]; };
extern "C" {
extern U32 lbl_803C5E3C[2];              // type id {value, mask}
extern char lbl_80350034[];              // "handright"
int fn_802A4D54(void* h);                // strip alive
int fn_8023B958(char*, const char*, BoneId*);            // out a3=1
Vec3f fn_8023BF5C(void*, int);
char* fn_8029AC10(int);                  // camera
void fn_802A4E48(void*, int, Vec3f*, Vec3f*);   // strip edge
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
    volatile float r = a * b;
    return r;
}
// Tether ribbon between the player's right hand and the held target (p+0x6744, raised 0.8 for one object type):
// a camera-facing strip (p+0x6748) 0.04 wide, one edge at each end.
extern "C" void fn_80119034(char* p)
{
    void* strip = F(GP(void), p, 0x6748);
    char* tgt = F(GP(char), p, 0x6744);
    if (strip == 0 || tgt == 0)
        return;
    if (!fn_802A4D54(strip))
        return;
    PORT_TEMP0(BoneId, bone);
    fn_8023B958(p, lbl_80350034, &bone);
    Vec3f A = fn_8023BF5C(p, bone.id);
    float bx = F(F32, tgt, 0x34), by = F(F32, tgt, 0x38), bz = F(F32, tgt, 0x3c);
    if ((F(U32, tgt, 0) & lbl_803C5E3C[1]) == lbl_803C5E3C[0])
        by = by + 0.8f;
    float dx = A.x - bx, dy = A.y - by, dz = A.z - bz;
    char* cam = fn_8029AC10(0);
    float ex = F(F32, cam, 0x2c4) - A.x, ey = F(F32, cam, 0x2c8) - A.y, ez = F(F32, cam, 0x2cc) - A.z;
    float nx = dy * ez - Mulf(ey, dz);
    float ny = ex * dz - Mulf(dx, ez);
    float nz = dx * ey - Mulf(ex, dy);
    float len = fn_8018CF54(Mulf(nx, nx) + Mulf(ny, ny) + Mulf(nz, nz));
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }
    nx *= 0.02f;
    ny *= 0.02f;
    nz *= 0.02f;
    {
        PORT_TEMP(Vec3f, e0)(A.x + nx, A.y + ny, A.z + nz);
        PORT_TEMP(Vec3f, e1)(A.x - nx, A.y - ny, A.z - nz);
        fn_802A4E48(F(GP(void), p, 0x6748), 0, &e0, &e1);
    }
    {
        PORT_TEMP(Vec3f, e0)(bx + nx, by + ny, bz + nz);
        PORT_TEMP(Vec3f, e1)(bx - nx, by - ny, bz - nz);
        fn_802A4E48(F(GP(void), p, 0x6748), 1, &e0, &e1);
    }
}
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0xc05ff1c2,0x92610038=0x408378b2,0x9261003c=0x3fabc363,0x926202c4=0xbf99de9e,0x926202c8=0x4104e4a6,0x926202cc=0x40aa4373
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0x3e733027,0x92610038=0x3e782fac,0x9261003c=0xc045c193,0x926202c4=0xc0882e05,0x926202c8=0x3f5e6809,0x926202cc=0xc0d4d0b8
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0xc092688f,0x92610038=0x4020c352,0x9261003c=0x3f6fe517,0x926202c4=0xc10b3df8,0x926202c8=0xc0ad4101,0x926202cc=0xc0cb0182
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0xc01f4fbe,0x92610038=0xbf61d837,0x9261003c=0x3f1918d1,0x926202c4=0xc028ed63,0x926202c8=0xc07fa676,0x926202cc=0x40e55723
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0xc007e804,0x92610038=0xbfe2a1a0,0x9261003c=0xc09a316e,0x926202c4=0xc0b6c078,0x926202c8=0xc0cd10fe,0x926202cc=0x40f460b2
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0xc016efd9,0x92610038=0xbf250708,0x9261003c=0xc0907e6a,0x926202c4=0xbff5cf86,0x926202c8=0x40db7e1e,0x926202cc=0xc0342b0e
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0x405e9577,0x92610038=0x4043bffa,0x9261003c=0x401468ef,0x926202c4=0xbeb6303e,0x926202c8=0x410f5131,0x926202cc=0xbeb1144d
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0x3fef83d7,0x92610038=0x408f2754,0x9261003c=0xc01b4561,0x926202c4=0xc10e580a,0x926202c8=0x40b17d2a,0x926202cc=0xc0098563
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0xbfe5056d,0x92610038=0x4098c619,0x9261003c=0x3f2c9ead,0x926202c4=0xc07c1128,0x926202c8=0xc03b6ead,0x926202cc=0xc0af0fe8
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0x40374534,0x92610038=0xc021a33e,0x9261003c=0xc03615c8,0x926202c4=0xc0302967,0x926202c8=0xc0e0cb4f,0x926202cc=0xbfcf6863
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0xbfefc400,0x92610038=0xc0674e2b,0x9261003c=0xc09c88f8,0x926202c4=0xc103c721,0x926202c8=0xc108683e,0x926202cc=0xc021173f
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0x402794ed,0x92610038=0x3e1a3363,0x9261003c=0xbeffe15e,0x926202c4=0x4036a26b,0x926202c8=0x400fc7e9,0x926202cc=0xbfda9e78
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0xc091509a,0x92610038=0x3fbb6d4d,0x9261003c=0xc045d380,0x926202c4=0xbf773f32,0x926202c8=0xc0965621,0x926202cc=0xc02df6dc
// ppcdiff-run: PPC_RET=fn_802A4D54=0,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0xc055109e,0x92610038=0x409090bf,0x9261003c=0x4038d39d,0x926202c4=0x404473be,0x926202c8=0x405f35c2,0x926202cc=0x4004cfef
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0,a1+0x6744=0x92610000,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=7,0x92610034=0xbffa58aa,0x92610038=0x401aac67,0x9261003c=0xc021051c,0x926202c4=0xbe999214,0x926202c8=0xc0dcb45f,0x926202cc=0x40572085
// ppcdiff-run: PPC_RET=fn_802A4D54=1,fn_8029AC10=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x6748=0x92600000,a1+0x6744=0,0x803C5E3C=7,0x803C5E40=0xff,0x92610000=9,0x92610034=0x4060a8ad,0x92610038=0x404ebd49,0x9261003c=0x40665afc,0x926202c4=0x40e9db68,0x926202c8=0x41093451,0x926202cc=0x40d6f797
