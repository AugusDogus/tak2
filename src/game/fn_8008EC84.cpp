// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern S32 lbl_8040706C;
extern GP(char) lbl_80405778;
extern char lbl_8034BB90[];              // ""
extern char lbl_803A02B2[];              // sound table (0x68 byte entries)
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8008BA90(char*, char*);
struct Desc2 { S32 w[2]; };
void fn_802760C4(char*, Desc2*);         // out a2=2
char* fn_800A08A0(char*, Desc2*, Vec3f*, char*, Vec3f*, Vec3f*, int, int, float, float);
void fn_801B20C4(Vec3f*);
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
}

// Sprays the debris/sparks of a hit: the shots in the node list at p+0x7ac are rotated into the actor frame
// (p+0x40) and spawned as objects thrown toward `tgt` with randomised speed, then the hit effect and sound
// are played (p+0x5fe effect name, p+0x662 / p+0x5cc sound keys) and the actor state is reset.
extern "C" void fn_8008EC84(char* p, Vec3f* tgt, Vec3f* d) {
    Vec3f nd(-d->x, -d->y, -d->z);
    Vec3f W(nd.x * 10.0f, -0.1f, nd.z * 10.0f);
    Vec3f U(0.0f, 1.0f, 0.0f);
    Vec3f R(d->y * U.z - U.y * d->z, U.x * d->z - d->x * U.z, d->x * U.y - U.x * d->y);
    Vec3f nR(-R.x, -R.y, -R.z);
    fn_8008BA90(p + 0x5cc, p + 0x7ac);
    for (char* cur = F(char*, p, 0x7ac); cur != 0; cur = F(char*, cur, 0x14)) {
        const Mtx33& M = F(Mtx33, p, 0x40);
        Vec3f V = F(Vec3f, cur, 8) * M;
        F(Vec3f, cur, 8) = V;
        PORT_TEMP(Vec3f, dd)(tgt->x - F(float, p, 0x34), tgt->y - F(float, p, 0x38), tgt->z - F(float, p, 0x3c));
        dd.Normalize();
        float r1 = fn_801CDFCC(&lbl_80405F88, 1.5f, 2.5f);
        float r2 = fn_801CDFCC(&lbl_80405F88, 1.0f, 2.0f);
        dd.x = dd.x * r1;
        dd.y = dd.y * r1;
        dd.z = dd.z * r1;
        dd.y = dd.y * r2;
        float r3 = fn_801CDFCC(&lbl_80405F88, 2.0f, 5.5f);
        PORT_TEMP(Vec3f, v2)(nR.x * r3, nR.y * r3, nR.z * r3);
        PORT_TEMP0(Desc2, desc);
        fn_802760C4(F(char*, cur, 0), &desc);
        char* obj = (char*)::operator new(0x37c);
        PORT_TEMP(Vec3f, pos2)(F(float, p, 0x34) + F(float, cur, 8), F(float, p, 0x38) + F(float, cur, 0xc),
                   F(float, p, 0x3c) + F(float, cur, 0x10));
        F(char*, cur, 4) = fn_800A08A0(obj, &desc, &pos2, p + 0x40, &dd, &v2, 0, F(int, p, 0x764), F(float, p, 0x794), 2.0f);
        PORT_TEMP(Vec3f, w2)(W.x, W.y, W.z);
        fn_801B20C4(&w2);
        char* o = F(char*, cur, 4);
        F(float, o, 0x1a0) = 999.9999389648438f;
        F(float, o, 0x19c) = 0.001f;
        F(int, F(char*, cur, 4), 0x128) = lbl_8040706C;
        fn_80253E94(lbl_80405778, F(char*, cur, 4));
        if (F(unsigned char, p, 0x630) != 0) fn_800A09C4(F(char*, cur, 4), p + 0x630);
    }
    if (F(unsigned char, p, 0x5fe) != 0) {
        PORT_TEMP(Vec3f, pos)(F(float, p, 0x34), F(float, p, 0x38), F(float, p, 0x3c));
        pos.y = pos.y + 1.0f;
        PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
        fn_8028D774(p + 0x5fe, &pos, &up, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    char* key = p + 0x662;
    if (fn_80190D44(key, lbl_8034BB90) == 0) {
        char* e = lbl_803A02B2;
        for (unsigned i = 0; i <= 6; i++, e += 0x68) {
            if (fn_80190C20(e - 0x32, p + 0x5cc) == 0) {
                fn_801C0BD0(e, p, 0, F(float, e, 0x32), 0.0f);
                break;
            }
        }
    } else {
        fn_801C0A78(key, p + 0x34, 0, 0);
    }
    if (F(int, p, 0x754) != 0) fn_8008F3E8(p);
    fn_800922E4(p, 0.0f);
    F(int, p, 0x75c) = 0;
    F(int, p, 0x7b0) = 0;
    fn_8020B34C(p);
}
