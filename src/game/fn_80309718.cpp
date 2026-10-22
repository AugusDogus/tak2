// ppcdiff-run: PPC_ARGS=a4=3,a5=2,a6=1
// ppcdiff-run: PPC_ARGS=a4=3,a5=2,a6=0
// ppcdiff-run: PPC_ARGS=a4=3,a5=2,a6=1,f4=0.0,f5=0.0,f6=0.0
// ppcdiff-run: PPC_ARGS=a4=0,a5=2,a6=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8038B4E0[], lbl_8038B8D0[];     // vtables (base, final)
extern F32 lbl_80406F6C;                        // 2 pi
char* fn_801BA0CC(int, int);
void fn_80191044(char*, const char*, int);      // strncpy
void fn_801BD8DC(char*, char*, char*, int);
void fn_80307C8C(char*);
void fn_8029AEA0(char*, int, int);
char* fn_801BB8D8(int);                         // new
char* fn_801BB95C(int);                         // new[]
char* fn_802BD850(char*);
void fn_802BD944(char*, int);
char* fn_802C0BCC(char*);
void fn_802C0C28(char*, int, int, char*);
void fn_802BDD68(char*, char*);
void fn_8030B5BC(char*);
float fn_8020CA60();
void* memset(void*, int, ...);                 // out a1=8
}
struct V4 { S32 a, b, c, d; };

// Particle emitter constructor (returns this); `name` is the effect label copied into +0x2c.
extern "C" char* fn_80309718(char* p, Vec3f* a, Vec3f* b, int i80, int i84, int i9c, int i94, V4* c1,
                             float f88, float f8c, float f90, float f60, float f64, float f68, float f98, float ff4,
                             V4* c2, V4* c3, float s1, float s2, int s3, float s4, float s5) {
    F(GP(char), p, 0) = lbl_8038B4E0;
    F(GP(char), p, 0x40) = fn_801BA0CC(0xb0, 8);
    F(GP(char), p, 0x44) = fn_801BA0CC(0x40, 8);
    fn_80191044(p + 0x2c, "WorldSpaceDistortion", 0x13);
    F(S8, p, 0x3f) = 0;
    F(F32, p, 4) = 0.0f;
    F(F32, p, 8) = 0.0f;
    F(F32, p, 0xc) = 0.0f;
    F(F32, p, 0x10) = 100000.0f;
    F(Vec3f, p, 0x14) = F(Vec3f, p, 4) - Vec3f(F(F32, p, 0x10), F(F32, p, 0x10), F(F32, p, 0x10));
    F(Vec3f, p, 0x20) = F(Vec3f, p, 4) + Vec3f(F(F32, p, 0x10), F(F32, p, 0x10), F(F32, p, 0x10));
    fn_801BD8DC(p, F(GP(char), p, 0x40), F(GP(char), p, 0x44), 1);
    char* q = F(GP(char), p, 0x40);
    F(U16, q, 2) |= 0x1408;
    F(U8, q, 1) |= 1;
    F32* m = (F32*)(q + 0x10);
    m[0] = 1.0f;
    m[15] = 1.0f; m[5] = 1.0f; m[10] = 1.0f;
    m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 0.0f; m[9] = 0.0f;
    m[11] = 0.0f; m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    fn_80307C8C(F(GP(char), p, 0x40));
    fn_8029AEA0(F(GP(char), p, 0x40), 0, 0);
    F(GP(char), p, 0) = lbl_8038B8D0;
    F(Vec3f, p, 0x48) = *a;
    F(Vec3f, p, 0x54) = *b;
    F(F32, p, 0x60) = f60;
    F(F32, p, 0x64) = f64;
    F(F32, p, 0x68) = f68;
    F(S32, p, 0x80) = i80;
    F(S32, p, 0x84) = i84;
    F(F32, p, 0x88) = f88;
    F(F32, p, 0x8c) = f8c;
    F(F32, p, 0x90) = f90;
    F(S32, p, 0x94) = i94;
    F(F32, p, 0x98) = f98;
    F(S32, p, 0x9c) = i9c;
    F(V4, p, 0xb8) = *c1;
    F(V4, p, 0xc8) = *c2;
    F(V4, p, 0xd8) = *c3;
    F(F32, p, 0xf4) = ff4;
    F(F32, p, 0xf8) = s1;
    F(F32, p, 0xfc) = s2;
    F(F32, p, 0x100) = s4;
    F(F32, p, 0x104) = s5;
    F(S32, p, 0x108) = s3;
    F(F32, p, 0xe8) = F(F32, c1, 0xc);
    F(F32, p, 0xec) = F(F32, c2, 0xc);
    F(F32, p, 0xf0) = F(F32, c3, 0xc);
    int z = 0;
    if (F(F32, p, 0x60) == 0.0f && F(F32, p, 0x64) == 0.0f && F(F32, p, 0x68) == 0.0f) z = 1;
    F(S32, p, 0xa0) = z;
    F(F32, p, 0x78) = 0.0f;
    F(F32, p, 0x7c) = 1.0f;
    F(F32, p, 0x74) = 0.0f;
    F(S32, p, 0xb0) = F(S32, p, 0x80) * (F(S32, p, 0x84) + 1);
    char* o = fn_802BD850(fn_801BB8D8(0x1c));
    F(GP(char), p, 0xa8) = o;
    fn_802BD944(o, 0);
    PORT_TEMP0(S32, blk[8]);
    memset(blk, 0, 0x20);
    blk[0] = 2;
    F(GP(char), p, 0xac) = fn_802C0BCC(fn_801BB8D8(4));
    fn_802C0C28(F(GP(char), p, 0xac), F(S32, p, 0xb0), 9, (char*)blk);
    fn_802BDD68(F(GP(char), p, 0xa8), F(GP(char), p, 0xac));
    if (F(S32, p, 0x9c) != 0) {
        F(GP(char), p, 0xa4) = fn_801BB95C(F(S32, p, 0xb0) * 4);
        for (int i = 0; i < F(S32, p, 0xb0); i++) F(F32, F(GP(char), p, 0xa4), i * 4) = fn_8020CA60() * lbl_80406F6C;
    } else {
        F(S32, p, 0xa4) = 0;
    }
    fn_8030B5BC(p);
    return p;
}
