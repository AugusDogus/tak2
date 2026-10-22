#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
struct Desc2 { S32 w[2]; };
extern "C" {
extern GP(char) const lbl_80405778;
extern char lbl_803D5340[];              // message hub
extern char lbl_8034BB90[];              // ""
extern char lbl_803A0280[];              // sound table (0x68 byte entries: key, +0x32 sound name, +0x64 volume)
void fn_802760C4(char*, Desc2*);         // out a2=2
char* fn_800A08A0(char*, Desc2*, Vec3f*, char*, Vec3f*, Vec3f*, int, int, float, float);   // in a2=2 a3=3 a5=3 a6=3
void fn_80253E94(char*, char*);
void fn_800A09C4(char*, char*);
void fn_8028D774(const char*, Vec3f*, Vec3f*, int, int, int, float, float, float, float, int, int, int, int);
int fn_80190D44(const char*, const char*);   // strcmp
int fn_80190C20(const char*, const char*);   // strcmp
void fn_801C0BD0(char*, char*, int, float, float);
int fn_801C0A78(const char*, char*, int, int);
void fn_800922E4(void*, float);
void fn_8020B34C(char*);
void fn_801CA6EC(void*, int, void*, void*, void*);
}

// Breaks the object apart without an impulse (see fn_8008D7F0): every piece in the node list at p+0x7ac is rotated
// into the actor frame (p+0x40) and spawned as a thrown object dropping straight down (velocity (0, -1, 0), spin axis
// = its own direction x4). Then the break effect at the object, the break sound and the "broken" notification.
extern "C" void fn_8008E868(char* p)
{
    for (char* cur = F(GP(char), p, 0x7ac); cur != 0; cur = F(GP(char), cur, 0x14)) {
        const Mtx33& M = F(Mtx33, p, 0x40);
        Vec3f V = F(Vec3f, cur, 8) * M;
        F(Vec3f, cur, 8) = V;
        PORT_TEMP(Vec3f, n)(V.x, V.y, V.z);
        n.Normalize();
        PORT_TEMP(Vec3f, side)(n.x * 4.0f, n.y * 4.0f, n.z * 4.0f);
        n.x = 0.0f;
        n.z = 0.0f;
        n.y = -1.0f;
        PORT_TEMP0(Desc2, desc);
        fn_802760C4(F(GP(char), cur, 0), &desc);
        char* obj = (char*)::operator new(0x37c);
        PORT_TEMP(Vec3f, pos2)(F(F32, p, 0x34) + F(F32, cur, 8), F(F32, p, 0x38) + F(F32, cur, 0xc), F(F32, p, 0x3c) + F(F32, cur, 0x10));
        F(GP(char), cur, 4) = fn_800A08A0(obj, &desc, &pos2, p + 0x40, &n, &side, F(S32, p, 0x760), F(S32, p, 0x764), F(F32, p, 0x794), 2.0f);
        fn_80253E94(lbl_80405778, F(GP(char), cur, 4));
        if (F(U8, p, 0x630) != 0)
            fn_800A09C4(F(GP(char), cur, 4), p + 0x630);
    }
    if (F(U8, p, 0x5fe) != 0) {
        PORT_TEMP(Vec3f, pos)(F(F32, p, 0x34), F(F32, p, 0x38), F(F32, p, 0x3c));
        fn_8028D774(p + 0x5fe, &pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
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
    fn_800922E4(p, 0.0f);
    F(S32, p, 0x75c) = 0;
    F(S32, p, 0x7b0) = 0;
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, p + 0x194);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0x41000000,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0x41000000,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0x41000000,a1+0x630=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=1 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0,a1+0x630=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0,a1+0x630=0x41000000
