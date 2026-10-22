#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=0,a2=0xffff
inline void* operator new(unsigned, void* p) { return p; }
extern "C" {
extern const F32 lbl_80384548[];       // 0.0
extern const F32 lbl_8038454C[];       // 1.0
extern char lbl_803D617C[];              // global A
extern char lbl_803D61C4[];              // global B (0x24 bytes)
extern char lbl_803D68C0[];              // global C (0x148 bytes)
extern char lbl_803D6AD4[];              // global D
extern F32 lbl_803D6AB4[8];            // unit quad texture coordinates
extern F32 lbl_803D6AE4[10];           // (0,0,0) (1,1,1) (0,0,0) 1
extern S32 lbl_80406058;
extern S32 lbl_8040605C;
void fn_80278260(char*);                 // A ctor
void fn_802782E0(char*, int);            // A dtor
void fn_80280890(char*);                 // B ctor
void fn_802808B0(char*, int);            // B dtor
void fn_801CDE2C(S32*, int);
void fn_8029A2C0(char*);                 // C ctor
void fn_8029A340(char*, int);            // C dtor
void fn_802A527C(char*);                 // D ctor
void fn_802A52A0(char*, int);            // D dtor
}
struct E { char c[4]; E() {} };
struct VV { F32 x, y, z; };
struct Tb { VV a, b, c; F32 d; };
struct A { E e[8]; A() { fn_80278260((char*)this); } };
struct Q { E a[4]; E b[4]; Q() {
        float z = lbl_80384548[0], o = lbl_8038454C[0];
        F32* p = lbl_803D6AB4;
        p[0] = z; p[1] = z;
        p += 2; p[0] = o; p[1] = z;
        p += 2; p[0] = o; p[1] = o;
        p += 2; p[0] = z; p[1] = o;
} };
// Static initialisation (init != 0) / destruction of the TU's globals, priority 0xffff.
extern "C" void fn_802B1210(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        new (lbl_803D617C) A;
        fn_80280890(lbl_803D61C4);
        fn_801CDE2C(&lbl_80406058, 0);
        fn_8029A2C0(lbl_803D68C0);
        new (lbl_803D6AB4) Q;
        float z = lbl_80384548[0], o = lbl_8038454C[0];
        fn_801CDE2C(&lbl_8040605C, 0);
        fn_802A527C(lbl_803D6AD4);
        Tb* t = (Tb*)lbl_803D6AE4;
        VV* pb = &t->b; VV* pc = &t->c;
        t->a.x = z; pc->z = z; t->d = o; pb->z = o; t->a.y = z; t->a.z = z; t->b.x = o; pb->y = o; t->c.x = z; pc->y = z;
    } else {
        fn_802A52A0(lbl_803D6AD4, 2);
        fn_8029A340(lbl_803D68C0, 2);
        fn_802808B0(lbl_803D61C4, 2);
        fn_802782E0(lbl_803D617C, 2);
    }
}
