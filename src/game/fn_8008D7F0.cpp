#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
struct Desc2 { S32 w[2]; };
struct Blast { S32 kind, who; F32 pos[3]; F32 half, radius, power; S32 on; };
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern GP(char) lbl_80405778;
extern GP(char) lbl_8040572C;
extern char lbl_803D5340[];              // message hub
extern char lbl_8034BB90[];              // ""
extern char lbl_803A0280[];              // sound table (0x68 byte entries: key, +0x32 sound name, +0x64 volume)
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_802760C4(char*, Desc2*);         // out a2=2
char* fn_800A08A0(char*, Desc2*, Vec3f*, char*, Vec3f*, Vec3f*, int, int, float, float);   // in a2=2 a3=3 a5=3 a6=3
void fn_80253E94(char*, char*);
void fn_800A09C4(char*, char*);
void fn_8028D774(const char*, Vec3f*, Vec3f*, int, int, int, float, float, float, float, int, int, int, int);
int fn_80190D44(const char*, const char*);   // strcmp
int fn_80190C20(const char*, const char*);   // strcmp
void fn_801C0BD0(char*, char*, int, float, float);
int fn_801C0A78(const char*, char*, int, int);
void fn_8008F3E8(char*);
void fn_800922E4(void*, float);
void fn_8020B34C(char*);
void fn_801CA8D4(void*, int, Blast*, void*);      // in a3=9
void fn_80215348(float, float, float, float, float, void*, Vec3f*);
void fn_801CA6EC(void*, int, void*, void*, void*);
}

// Breaks the object apart: every piece in the node list at p+0x7ac is rotated into the actor frame (p+0x40) and spawned as
// a thrown object. Kinds 1..6 scatter sideways and up (6), kind 7 down (-6), the rest fly out along their own offset
// (x4, +5 up); `v` is added to all. Then the break effect and sound, an optional blast message (p+0x704) and the
// "broken" notification.
extern "C" void fn_8008D7F0(char* p, Vec3f* v)
{
    for (char* cur = F(GP(char), p, 0x7ac); cur != 0; cur = F(GP(char), cur, 0x14)) {
        S32 kind = F(S32, p, 0x6f8);
        const Mtx33& M = F(Mtx33, p, 0x40);
        Vec3f V = F(Vec3f, cur, 8) * M;
        F(Vec3f, cur, 8) = V;
        PORT_TEMP(Vec3f, n)(V.x, V.y, V.z);
        n.Normalize();
        PORT_TEMP0(Vec3f, side);
        if ((U32)(kind - 1) <= 5 || kind == 7) {
            side = n;
            n.x = n.x + v->x;
            n.y = n.y + v->y;
            n.z = n.z + v->z;
            float r1 = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            n.x = n.x * r1;
            float r2 = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            n.z = n.z * r2;
            n.y = kind == 7 ? -6.0f : 6.0f;
        } else {
            side.x = n.x * 4.0f;
            side.y = n.y * 4.0f;
            side.z = n.z * 4.0f;
            n.x = n.x * 4.0f;
            n.y = n.y * 4.0f;
            n.z = n.z * 4.0f;
            n.y = n.y + 5.0f;
            n.x = n.x + v->x;
            n.y = n.y + v->y;
            n.z = n.z + v->z;
        }
        PORT_TEMP0(Desc2, desc);
        fn_802760C4(F(GP(char), cur, 0), &desc);
        char* obj = (char*)::operator new(0x37c);
        PORT_TEMP(Vec3f, pos2)(F(F32, p, 0x34) + F(F32, cur, 8), F(F32, p, 0x38) + F(F32, cur, 0xc), F(F32, p, 0x3c) + F(F32, cur, 0x10));
        F(GP(char), cur, 4) = fn_800A08A0(obj, &desc, &pos2, p + 0x40, &n, &side, F(S32, p, 0x760), F(S32, p, 0x764), F(F32, p, 0x794), 2.0f);
        fn_80253E94(lbl_80405778, F(GP(char), cur, 4));
        if (F(U8, p, 0x630) != 0)
            fn_800A09C4(F(GP(char), cur, 4), p + 0x630);
        if (F(U8, p, 0x5fe) != 0 && F(S32, p, 0x744) != 0) {
            PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
            PORT_TEMP(Vec3f, at)(F(F32, p, 0x34) + F(F32, cur, 8), F(F32, p, 0x38) + F(F32, cur, 0xc), F(F32, p, 0x3c) + F(F32, cur, 0x10));
            fn_8028D774(p + 0x5fe, &at, &up, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        }
    }
    if (F(U8, p, 0x5fe) != 0 && F(S32, p, 0x744) == 0) {
        PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
        PORT_TEMP(Vec3f, pos)(F(F32, p, 0x34), F(F32, p, 0x38), F(F32, p, 0x3c));
        pos.y = pos.y + 1.0f;
        fn_8028D774(p + 0x5fe, &pos, &up, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    char* key = p + 0x662;
    if (fn_80190D44(key, lbl_8034BB90) == 0) {
        char* e = lbl_803A0280;
        for (unsigned i = 0; i <= 6; i++, e += 0x68) {
            if (fn_80190C20(e, p + 0x5cc) == 0) {
                fn_801C0BD0(e + 0x32, p, 0, F(F32, e, 0x64), 0.0f);
                break;
            }
        }
    } else {
        fn_801C0A78(key, p + 0x34, 0, 0);
    }
    if (F(S32, p, 0x754) != 0)
        fn_8008F3E8(p);
    fn_800922E4(p, 0.0f);
    F(S32, p, 0x7b0) = 0;
    F(S32, p, 0x75c) = 0;
    if (F(S32, p, 0x704) != 0) {
        PORT_TEMP0(Blast, b);
        b.kind = 4;
        b.who = -1;
        b.pos[0] = F(F32, p, 0x34);
        b.pos[1] = F(F32, p, 0x38);
        b.pos[2] = F(F32, p, 0x3c);
        b.half = F(F32, p, 0x788) * 0.5f;
        b.radius = F(F32, p, 0x788);
        b.power = F(F32, p, 0x78c);
        b.on = 1;
        fn_801CA8D4(lbl_803D5340, 0xb0015, &b, p);
        PORT_TEMP(Vec3f, c)(F(F32, p, 0x34), F(F32, p, 0x38), F(F32, p, 0x3c));
        fn_80215348(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, lbl_8040572C, &c);
    }
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, p + 0x194);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=1,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0,a1+0x704=1,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=6,a1+0x5fe=0,a1+0x744=0,a1+0x630=0x41000000,a1+0x704=1,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=7,a1+0x5fe=0,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=0,a1+0x5fe=0x41000000,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=8,a1+0x5fe=0,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=3,a1+0x5fe=0x41000000,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=7,a1+0x5fe=0,a1+0x744=1,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=9,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0,a1+0x704=1,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=2,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=5,a1+0x5fe=0,a1+0x744=0,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=7,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=12,a1+0x5fe=0,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+0x7ac=0
