#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_803D527C[];
extern F32 lbl_803D525C[];
extern char lbl_8035C97C[], lbl_8035C98C[], lbl_8035C998[], lbl_8035C9A8[];
void fn_801E8C54(char*, float);
void fn_801C0BFC(char*, char*, int);
int fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
void fn_800B6808(char*, int);
void fn_800B65C8(char*, int);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_802523D0(char*);
void fn_800D2E30(char*, float);
void fn_800D0D48(char*);
void fn_8020B538(char*, float, float);
int fn_8023B8C8(char*, int, int, int, int);
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void E11(int); VS5(c) virtual void E17(); VS2(d) virtual void E20(); };

// Object state machine (p+0x934: 0 spawn effects by kind p+0x824 (fall-through 0 -> 2 -> 1), 1 push the objects of the
// list at p+0xa78 into place until the timer p+0x890 runs out, 5 shut down).
extern "C" void fn_800C8F94(char* p) {
    if (F(int, p, 0x960) != 0) return;
    int st = F(int, p, 0x934);
    if (st == 0) {
        if (F(int, p, 0x86c) != 0) F(Vec3f, p, 0x34) = F(Vec3f, p, 0xa84);
        F(int, p, 0x378) = st;
        F(int, p, 0x374) = st;
        F(int, p, 0x28) = st;
        fn_801E8C54(p, 0.0f);
        int k = F(int, p, 0x824);
        switch (k) {
        case 0:
            F(float, p, 0x890) = lbl_803D527C[0] + 2.0f;
            fn_801C0BFC(lbl_8035C97C, p + 0x34, 0);
            fn_8028D774(lbl_8035C98C, p + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, k, k);
            fn_800B6808(p, 1);
        case 2:
            F(float, p, 0x890) = lbl_803D527C[0] + 2.0f;
            fn_801C0BFC(lbl_8035C998, p + 0x34, 0);
            fn_8028D774(lbl_8035C998, p + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B6808(p, 1);
        case 1:
            F(float, p, 0x890) = lbl_803D527C[0] + 2.0f;
            fn_801C0BFC(lbl_8035C9A8, p + 0x34, 0);
            fn_8028D774(lbl_8035C9A8, p + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B6808(p, 1);
            break;
        default:
            break;
        }
    } else if (st == 1) {
        int k = F(int, p, 0x824);
        if (k > 2 || k < 0) return;
        F32* clk = lbl_803D525C;
        if (!(clk[8] < F(float, p, 0x890))) fn_800B6808(p, 5);
        for (char* n = F(char*, p, 0xa78); n != 0; n = F(char*, n, 4)) {
            Vec3f* mp = (Vec3f*)(p + 0x34);
            char* obj = F(char*, n, 0);
            if (!(F(float, obj, 0x38) >= mp->y - 3.0f)) F(float, obj, 0x38) = mp->y;
            if (F(float, n, 8) >= clk[8] + 1.0f) continue;
            Vec3f d = *mp - F(Vec3f, F(char*, n, 0), 0x34);
            Vec3f v;
            v = d;
            float ang = Atan2(v.x, v.z);
            float s = fn_8018D424(ang);
            float c = fn_8018D25C(ang);
            char* ob = F(char*, n, 0);
            F32* m = (F32*)(ob + 0x40);
            m[6] = s; m[8] = c; m[2] = -s; m[0] = c; m[1] = 0.0f; m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f; m[7] = 0.0f;
            v = Vec3f(0.0f, 0.0f, 0.0f);
            float t = F(float, n, 8);
            if (t >= clk[8]) {
                v.z = 3.5f - (t - clk[8]);
                v.x = 4.0f;
            } else {
                v.z = 3.5f;
                v.x = 9.0f;
            }
            Vec3f w = v * F(Mtx33, F(char*, n, 0), 0x40);
            v = w;
            float dy = F(float, F(char*, n, 0), 0x38) - mp->y;
            if (!(dy >= 1.0f)) {
                if (!(dy >= 1.5f)) v.y = 0.5f;
                else v.y = 1.0f;
            }
            F(Vec3f, F(char*, n, 0), 0x64) = v;
            ((Obj*)F(char*, n, 0))->E20();
            ((Obj*)F(char*, n, 0))->E17();
        }
    } else if (st == 5) {
        ((Obj*)p)->E11(0);
        fn_802523D0(p);
        fn_800D2E30(p, 0.0f);
        F(float, p, 0x830) = 1.0f;
        fn_800B65C8(p, 1);
        int k = F(int, p, 0x824);
        if (k == 1) return;
        if (k == 2) {
            fn_800D0D48(p);
            fn_8020B538(p, 0.5f, 0.8f);
        } else if (k == 0) {
            fn_8020B538(p, 0.5f, 0.8f);
            fn_8023B8C8(p, 0x900, 0, 0, 0);
            fn_800D0D48(p);
            F(int, p, 0x960) = 1;
            F(float, p, 0x964) = lbl_803D527C[0];
        }
    }
}
