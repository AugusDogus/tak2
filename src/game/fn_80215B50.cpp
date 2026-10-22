#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802159E0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037F134[], lbl_8037F138[], lbl_8037F13C[], lbl_8037F140[];
extern F32 lbl_803D5278[];
extern char lbl_803D5340[];
void fn_802A5A0C(void*, int, unsigned);
void fn_801CA6EC(void*, int, int, int, int);
int fn_802159E0(void*);
int fn_80215820(void*);
float fn_80215838(void*, float);
void fn_802159F8(void*, float, void*, int);
Vec3f fn_80215DEC(float, Vec3f*, Vec3f*);
void fn_8021428C(void*, void*, void*, void*);
}
extern "C" void fn_80215B50(char* o, void* arg)
{
    if (F(char*, o, 0x98)) {
        if (F(int, o, 0x9c)) {
            delete F(char*, o, 0x98);
            int id = F(int, o, 0xa0);
            F(int, o, 0x9c) = 0;
            F(int, o, 0x98) = 0;
            if (id)
                fn_801CA6EC(lbl_803D5340, id, 0, 0, 0);
        } else
            fn_802A5A0C(F(char*, o, 0x98), 3, (unsigned short)(int)(lbl_803D5278[0] * lbl_8037F134[0]));
    }
    Vec3f t(lbl_8037F138[0], lbl_8037F13C[0], lbl_8037F138[0]);
    char* p1 = o + 0x10;
    if (F(float, o, 0x5c) > lbl_8037F138[0]) {
        float a = F(float, o, 0x5c) - lbl_803D5278[0];
        F(float, o, 0x5c) = a;
        if (!(a >= lbl_8037F138[0]))
            F(float, o, 0x5c) = lbl_8037F138[0];
        float f = lbl_8037F13C[0] - F(float, o, 0x5c) / F(float, o, 0x58);
        if (fn_802159E0(o + 0x68)) {
            if (fn_80215820(o + 0x78))
                f = fn_80215838(o + 0x78, F(float, o, 0x58) - F(float, o, 0x5c)) * lbl_8037F140[0];
            fn_802159F8(o + 0x68, f, p1, 0);
        } else {
            Vec3f r = fn_80215DEC(f, (Vec3f*)(o + 0x40), (Vec3f*)(o + 0x28));
            F(Vec3f, o, 0x10) = r;
        }
    }
    char* p2 = o + 0x1c;
    if (F(float, o, 0x64) > lbl_8037F138[0]) {
        float a = F(float, o, 0x64) - lbl_803D5278[0];
        F(float, o, 0x64) = a;
        if (!(a >= lbl_8037F138[0]))
            F(float, o, 0x64) = lbl_8037F138[0];
        float f = lbl_8037F13C[0] - F(float, o, 0x64) / F(float, o, 0x60);
        if (fn_802159E0(o + 0x80)) {
            if (fn_80215820(o + 0x90))
                f = fn_80215838(o + 0x90, F(float, o, 0x58) - F(float, o, 0x5c)) * lbl_8037F140[0];
            fn_802159F8(o + 0x80, f, p2, 0);
        } else {
            Vec3f r = fn_80215DEC(f, (Vec3f*)(o + 0x4c), (Vec3f*)(o + 0x34));
            F(Vec3f, o, 0x1c) = r;
        }
    }
    fn_8021428C(p1, p2, &t, arg);
}
