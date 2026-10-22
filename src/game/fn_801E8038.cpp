#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a2=2
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Oth { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS5(d) virtual int Q(void* who); };
struct Own { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS4(e) virtual char* Q(); };   // entry 36 (+0x128)
extern "C" {
extern TypeId lbl_803C5CFC[];
extern TypeId lbl_803C5D4C[];
extern S32 lbl_80407070, lbl_80407084, lbl_8040706C, lbl_80405BD4, lbl_80407088;
extern const F32 lbl_8037CC38[];
extern const F32 lbl_8037CC3C[];
extern char lbl_803D6148[];
int fn_802C16D0(void*, void*, Vec3f*, Vec3f*);  // out a3=3 a4=3
int fn_802C1648(void*, Vec3f*, Vec3f*);  // out a2=3 a3=3
void fn_802C217C(void*, Vec3f*, Vec3f*, F32*, F32*);  // out a4=1 a5=1
int fn_801E7370(void*, Vec3f*, Vec3f*);
}
static inline int IsT1(char* x) { return (F(unsigned, x, 0) & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value; }
static inline int IsT2(char* x) { return (F(unsigned, x, 0) & lbl_803C5D4C[0].mask) == lbl_803C5D4C[0].value; }
extern "C" int fn_801E8038(char* o, char* other, char* ctx)
{
    int A = lbl_80407070;
    F(int, o, 0x5c8) = A;
    int doPush = 1;
    int hit = 0;
    int isT1 = 0;
    int res = lbl_80407084;
    if (IsT1(other)) {
        isT1 = 1;
        int ok = 0;
        if (F(int, o, 0x4fc) != 0 && !(F(int, o, 0x128) & A)) {
            int m = ((Oth*)other)->Q(o);
            if (!(m & lbl_8040706C)) {
                int c = (F(int, other, 0x10) & lbl_80405BD4) != 0;
                if (!(c && F(int, o, 0x510) == 0)) {
                    if (!(IsT2(other) && F(int, other, 0x500) == 0))
                        ok = 1;
                }
            }
        }
        if (!ok)
            doPush = 0;
        int r7 = F(int, other, 0x128);
        int r6 = lbl_80407070;
        if (r7 & r6)
            doPush = 1;
        if (IsT1(other))
            F(int, o, 0x5c8) = r7;
        if (IsT2(other) && F(int, other, 0x5c8) == r6)
            F(int, o, 0x5c8) = F(int, other, 0x5c8);
    }
    if (F(int, o, 0x4b0) != 0 || F(int, o, 0x514) != 0)
        doPush = 0;
    Vec3f P;
    Vec3f Q;
    float a68;
    float b6c;
    int h;
    if (F(int, o, 0x508))
        h = fn_802C16D0(ctx, lbl_803D6148, &P, &Q);
    else
        h = fn_802C1648(ctx, &P, &Q);
    if (h) {
        fn_802C217C(ctx, &P, &Q, &a68, &b6c);
        if (F(char*, ctx, 0x18) == o) {
            Vec3f n(-Q.x, -Q.y, -Q.z);
            Q = n;
        }
        hit = 1;
    }
    if (doPush) {
        if (hit) {
            float s = (a68 + b6c) + lbl_8037CC38[0];
            Vec3f push(Q.x * s, Q.y * s, Q.z * s);
            Vec3f np(F(float, o, 0x34) + push.x, F(float, o, 0x38) + push.y, F(float, o, 0x3c) + push.z);
            F(Vec3f, o, 0x34) = np;
            Vec3f n2(F(float, o, 0x27c) + push.x, F(float, o, 0x280) + push.y, F(float, o, 0x284) + push.z);
            F(Vec3f, o, 0x27c) = n2;
            res |= lbl_80407088;
            char* lst = ((Own*)o)->Q();
            if (lst) {
                for (unsigned i = 0; i < F(unsigned, lst, 0xc); i++) {
                    char* e = F(char*, lst, 8) + i * 0x5c;
                    Vec3f ne(F(float, e, 0x50) + push.x, F(float, e, 0x54) + push.y, F(float, e, 0x58) + push.z);
                    F(Vec3f, e, 0x50) = ne;
                }
            }
            if (isT1) {
                if (push.y > lbl_8037CC3C[0]) {
                    F(int, o, 0x500) = 0;
                    char* w = F(char*, o, 0x80);
                    F(unsigned, w, 0x104) = F(unsigned, w, 0x104) & ~0x10000000u;
                }
            }
        }
        if (hit)
            res |= fn_801E7370(o, &P, &Q);
    }
    return res;
}
