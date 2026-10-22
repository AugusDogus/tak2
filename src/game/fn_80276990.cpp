#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_803D6A94, lbl_804057F4, lbl_804057E8, lbl_804057E4;
extern char lbl_803D617C[];
extern F32 lbl_803D6038[];
extern const F32 lbl_80383250[];
extern const F32 lbl_80383254[];
extern const F32 lbl_80383258[];
extern const F32 lbl_8038325C[];
extern const F32 lbl_80383260[];
void fn_802B1920(int, int);
int fn_802B1F64(float);
void fn_80276178(void*);
void fn_8023C8D4(void*);
struct Ret3 { F32 x, y, z; };   // 3-float result returned by value (the callee's definition)
Ret3 fn_8023C7B0(void*);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)  // out a1=3
void fn_8028AC1C(void*, float);
void fn_80277740(void*, int);
void fn_80277998(void*, Vec3f*, int, int);
void fn_80277F80(void*, float, float, int);
void fn_80278618(void*, int, Vec3f*, int);
void fn_802BA708(Vec3f*);
void fn_8027933C(void*, int);
void fn_802768FC(void*, float, void*);
void fn_80275E7C(void*, float, S32*, F32*, GP(void)*);  // out a2=1 a3=1 a4=2
int fn_802993EC(void);
void fn_802B74D4(void*);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void* fn_802B7538(void*);
void fn_802B973C(void*);
void fn_802B96B4(void);
void fn_802B1D28(int);
void fn_802B1D44(int);
void fn_802B410C(void*, void*, int, int);
void fn_8028AC74(void);
}
extern "C" void fn_80276990(char* o, float dt)
{
    lbl_804057E4 = (int)o;
    F(int, F(char*, o, 0x94), 0xc) = lbl_803D6A94;
    fn_802B1920(1, ((F(unsigned short, o, 2) ^ 2) >> 1) & 1);
    float f28 = F(float, o, 0x8c);
    if (f28 == lbl_80383250[0])
        return;
    F32* r23 = (F32*)(o + 0x10);
    fn_802B1920(9, ((F(unsigned short, o, 2) ^ 0x40) >> 6) & 1);
    fn_802B1920(0x10, ((F(unsigned short, o, 2) ^ 0x200) >> 9) & 1);
    if (F(unsigned, o, 0) & 0x8010) {
        fn_80276178(o);
        r23 = lbl_803D6038;
    }
    int r20 = 0;
    char* par = 0;
    char* pp = F(char*, F(char*, o, 0x94), 0x18);
    if (pp) {
        par = pp;
        if (F(int, par, 0xb0)) {
            r20 = 1;
            fn_8023C8D4(par);
            Vec3f buf;
            *(Ret3*)&buf = fn_8023C7B0(par);
            fn_8028AC1C(&buf, F(float, par, 0xc8));
        }
    }
    int c = F(int, lbl_803D617C, 0x30) != 0 && F(int, lbl_803D617C, 0x38) != 0;
    if (c) {
        if (F(int, o, 0xa0) && (F(unsigned short, o, 0x9a) & 1)) {
            lbl_804057F4 = 0;
            fn_802B1920(0x17, 1);
            char* q = F(char*, o, 0xa0);
            if (!(F(unsigned, q, 0x50) & 8))
                fn_80277740(q, F(unsigned short, o, 0x9a));
            char* p = F(char*, o, 0xc);
            int r28 = (p && F(int, p, 0x10)) ? 1 : 0;
            int r26 = (p && F(int, p, 0x10)) ? 1 : 0;
            Vec3f sum(F(float, o, 0x6c) + F(float, o, 0x60), F(float, o, 0x70) + F(float, o, 0x64), F(float, o, 0x74) + F(float, o, 0x68));
            Vec3f half(sum.x * lbl_80383254[0], sum.y * lbl_80383254[0], sum.z * lbl_80383254[0]);
            Vec3f hc = half;
            fn_80277998(F(char*, o, 0xa0), &hc, F(unsigned short, o, 0x9a), r28);
            fn_80277F80(F(char*, o, 0xa0), F(float, o, 0xa4), dt, r26);
            fn_80278618(F(char*, o, 0xa0), r28, &hc, F(unsigned short, o, 0x9a));
            if (r20) {
                Vec3f b2;
                *(Ret3*)&b2 = fn_8023C7B0(par);
                fn_802BA708(&b2);
            }
        } else if (lbl_804057F4 == 0) {
            fn_8027933C(lbl_803D617C, 0);
            lbl_804057F4 = 1;
        }
    }
    if (F(unsigned char, o, 1) & 0x20) {
        if (F(unsigned char, o, 1) & 2)
            fn_802B1920(6, 0);
        fn_802B1920(0x1e, fn_802B1F64(F(float, o, 0x8c)));
        fn_802768FC(o, dt, r23);
        return;
    }
    int a;
    float b;
    void* list[2];
    fn_80275E7C(o, dt, &a, &b, list);
    float f29 = lbl_80383250[0];
    int r28 = b < lbl_80383258[0];
    GP(void)* r25 = list + r28;
    do {
        char* obj = (char*)*r25;
        int idxa = a + r28;
        r25--;
        if (obj != 0) {
            float bb = b;
            if (!(__builtin_fabs(bb) < lbl_8038325C[0])) {
                int r27 = 1;
                int flag4 = (F(unsigned short, obj, 2) >> 11) & 1;
                float f31;
                if (r28 == 0) {
                    f31 = bb;
                    fn_802B1920(7, fn_802B1F64(lbl_80383250[0]));
                    fn_802B1920(8, fn_802B1F64(-dt));
                } else if (!flag4) {
                    f31 = lbl_80383258[0];
                    fn_802B1920(7, fn_802B1F64(lbl_80383260[0]));
                    fn_802B1920(8, fn_802B1F64(-dt));
                } else {
                    r27 = 0;
                    f31 = lbl_80383258[0] - bb;
                }
                if (F(unsigned short, o, 2) & 0x200)
                    r27 = 0;
                if (F(unsigned char, o, 1) & 2)
                    r27 = 0;
                f31 = f28 * f31;
                lbl_804057E8 = idxa;
                int r26 = 0;
                fn_802B1920(0x1e, fn_802B1F64(f31));
                f29 = f29 + f31;
                if (F(unsigned short, obj, 2) & 0x40) {
                    char* p = F(char*, o, 0xc);
                    if (!p || !F(int, p, 0x10))
                        return;
                }
                if (!fn_802993EC()) {
                    if (F(char*, o, 0x90))
                        fn_802B74D4(F(char*, o, 0x90));
                    fn_802B23A0(0);
                    fn_802BA2C4(2);
                    char* m = F(char*, o, 0x90);
                    if (m) {
                        if (F(unsigned short, m, 0xe) & 1) {
                            fn_802B973C(fn_802B7538(m));
                        } else
                            fn_802B96B4();
                    } else
                        fn_802B96B4();
                    if (F(unsigned char, o, 1) & 0x10) {
                        fn_802B1920(3, 8);
                        r26 = 1;
                        fn_802B1D28(3);
                    }
                }
                fn_802B1920(6, r27);
                fn_802B410C(obj, r23, F(int, o + 4, idxa * 4), F(int, o, 0xc));
                if (r26)
                    fn_802B1D44(3);
                fn_802B1920(6, 1);
                fn_802B1920(7, fn_802B1F64(lbl_80383250[0]));
                fn_802B1920(8, fn_802B1F64(lbl_80383258[0]));
                fn_802B1920(0x1a, fn_802B1F64(lbl_80383258[0]));
            }
        }
        r28--;
    } while (r28 >= 0);
    if (!(__builtin_fabs(f29) >= lbl_8038325C[0]))
        F(int, F(char*, o, 0x94), 0xc) = 0;
    if (r20)
        fn_8028AC74();
    lbl_804057E4 = 0;
}
