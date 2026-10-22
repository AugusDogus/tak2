#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D617C[];
extern Vec3f lbl_803D61B8;
extern int lbl_803D6180;
extern unsigned lbl_80406074[1];
extern const float lbl_80383340[];
void fn_80277740(void*, unsigned);
void fn_80277C90(void*, int, void*);
}
extern "C" void fn_80277998(char* o, Vec3f* pos, unsigned arg, int flag)
{
    int ok = 0;
    if (F(int, lbl_803D617C, 0x30))
        if (F(int, lbl_803D617C, 0x38))
            ok = 1;
    if (!ok)
        return;
    lbl_803D61B8 = *pos;
    lbl_80406074[0] = arg;
    if (F(unsigned, o, 0x50) & 1) {
        for (unsigned i = 0; i < F(unsigned, o, 4); i++) {
            char* it = F(char*, o, 8 + i * 8);
            Vec3f d(F(float, it, 0x10) - lbl_803D61B8.x, F(float, it, 0x14) - lbl_803D61B8.y, F(float, it, 0x18) - lbl_803D61B8.z);
            Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
            F(float, o, 0xc + i * 8) = sq.x + sq.y + sq.z;
        }
    }
    unsigned f = F(unsigned, o, 0x50);
    if (f & 2) {
        if (lbl_803D6180 != 0)
            F(unsigned, o, 0x50) = f & ~2u;
    } else if (F(int, lbl_803D617C, 4) == 0 && F(unsigned, lbl_803D617C, 0x10) <= 2)
        fn_80277740(o, arg);
    if (F(int, o, 0x50) == 0xf)
        return;
    int noflag = flag == 0;
    if (!(F(unsigned, o, 0x50) & 1)) {
        for (unsigned k = 0; k <= 1; k++)
            F(float, o, 0xc + k * 8) = lbl_80383340[0];
        F(int, o, 4) = 0;
    }
    if ((F(unsigned, o, 0x50) & 2) == 0 || lbl_803D6180 != 0) {
        for (int k = 0; k < 3; k++)
            F(float, o, 0x20 + k * 8) = lbl_80383340[0];
        F(int, o, 0x18) = 0;
    }
    if (!(F(unsigned, o, 0x50) & 4)) {
        for (int k = 0; k < 3; k++)
            F(float, o, 0x3c + k * 8) = lbl_80383340[0];
        F(int, o, 0x34) = 0;
    }
    int m = 3;
    if (!noflag)
        m = 2;
    for (unsigned i = 0; i < F(unsigned, lbl_803D617C, 0); i++) {
        char* it = F(char**, lbl_803D617C, 0x14)[i];
        if (F(unsigned, it, 0x70) & 1)
            fn_80277C90(o, 2, it);
    }
    for (unsigned i = 0; i < F(unsigned, lbl_803D617C, 4); i++) {
        char* it = F(char**, lbl_803D617C, 0x18)[i];
        if (F(unsigned, it, 0x70) & 1)
            fn_80277C90(o, m, it);
    }
}
