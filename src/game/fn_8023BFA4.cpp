#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void Upd(); };
extern "C" {
extern const float lbl_8038041C[], lbl_80380420[];
extern F32 lbl_803D5278[];
extern S32 lbl_80405770[1];
extern char lbl_803D5F38[];
void fn_8023AF58(void*, float);
void fn_801BDA74(void*, void*, int);
void fn_801BDE90(void*, void*, void*, int);
}
extern "C" void fn_8023BFA4(Obj* o)
{
    o->Upd();
    if (F(float, o, 0x114) > lbl_8038041C[0]) {
        float a = F(float, o, 0x114) - lbl_803D5278[0];
        F(float, o, 0x114) = a;
        if (!(a > lbl_8038041C[0])) {
            F(float, o, 0x114) = lbl_8038041C[0];
            fn_8023AF58(o, lbl_8038041C[0]);
        }
    }
    if (lbl_80405770[0] == 0)
        return;
    float one = lbl_80380420[0];
    float z = lbl_8038041C[0];
    Vec3f e0(one, z, z), e1(z, one, z), e2(z, z, one);
    F32* M = (F32*)((char*)o + 0x40);
    Vec3f T = F(Vec3f, o, 0x34);
    Vec3f* e[3] = { &e0, &e1, &e2 };
    for (int k = 0; k < 3; k++) {
        Vec3f w(e[k]->x * M[0] + e[k]->y * M[3] + e[k]->z * M[6],
                e[k]->x * M[1] + e[k]->y * M[4] + e[k]->z * M[7],
                e[k]->x * M[2] + e[k]->y * M[5] + e[k]->z * M[8]);
        Vec3f end(w.x + F(float, o, 0x34), w.y + F(float, o, 0x38), w.z + F(float, o, 0x3c));
        fn_801BDA74((char*)o + 0x34, &end, k);
    }
    char* p = F(char*, o, 0x80);
    fn_801BDE90(p + 0x60, p + 0x6c, lbl_803D5F38, 6);
}
