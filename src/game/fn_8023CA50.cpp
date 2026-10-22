#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS3(a) virtual void Go(void*); };
extern "C" {
extern U32 lbl_803D5268;
extern const F32 lbl_803D5278[];
extern S32 lbl_803D6A94;
extern const F32 lbl_80380498[];
extern const F32 lbl_8038049C[];
extern const F32 lbl_803804A0[];
extern const F32 lbl_803804B0[];
extern const F32 lbl_803804B4[];
void fn_801BCD70(int);
void fn_801BCE44(int);
void fn_80239DD0(void*, float);
int fn_80289EA8(int, int);
void fn_80289F10(int, int);
void fn_802A5A0C(void*, int, unsigned);
void fn_802B0D6C(void*, int, int);
void fn_8023CE74(void*, float);
}
extern "C" void fn_8023CA50(char* o, int a, int b)
{
    short ticks;
    if (b)
        ticks = (short)(int)((float)lbl_803D5268 * lbl_80380498[0] * lbl_8038049C[0] + lbl_803804A0[0]);
    else
        ticks = (short)(int)(lbl_803D5278[0] * lbl_8038049C[0] + lbl_803804A0[0]);
    fn_801BCD70(0x1c);
    if (F(int, o, 0x9c)) {
        F(int, o, 0x9c) = 0;
        a = 1;
    }
    if (F(int, o, 0x94) == 0 && a == 0)
        return;
    if (F(int, o, 0xa0))
        fn_80239DD0(F(void*, o, 0xa0), (float)(int)ticks * lbl_803804B0[0]);
    if (F(int, o, 0xa0) || F(int, o, 0xa4)) {
        if (fn_80289EA8(0, 0x10))
            fn_80289F10(0, 0);
    }
    fn_801BCE44(0x1c);
    fn_801BCD70(0x1d);
    for (int i = 0; i <= 2; i++) {
        char* P = F(char*, o, 0x80);
        char* slot = F(char*, P + 0xf0, i * 4);
        if (slot && F(int, slot, 0xc))
            fn_802A5A0C(P, i, (unsigned short)ticks);
    }
    if (ticks != 0 || a != 0) {
        char* P = F(char*, o, 0x80);
        char* q = F(char*, P, 0x174);
        if (q) {
            int eq = F(int, F(char*, P, 0x94), 0xc) == lbl_803D6A94;
            int r5 = a != 0;
            fn_802B0D6C(q, ticks, r5 | eq);
        }
    }
    fn_8023CE74(o, (float)(int)ticks * lbl_803804B0[0]);
    char* P = F(char*, o, 0x80);
    if (F(unsigned char, P, 1) & 0x20) {
        F(Anim*, P, 0x78)->Go(P);
    } else {
        float K = lbl_803804B4[0];
        char* t;
        if (!(F(unsigned short, P, 2) & 4))
            t = F(char*, P, 0x78);
        else {
            char* mm = F(char*, P, 0x78);
            if (!(K >= F(float, mm, 8)))
                t = F(char*, mm, 0);
            else if (!(K >= F(float, mm, 0xc)))
                t = F(char*, mm, 4);
            else
                t = F(char*, mm, 8);
        }
        if (t) {
            Vec3f v(F(float, t, 4), F(float, t, 8), F(float, t, 0xc));
            F32* M = (F32*)(P + 0x10);
            Vec3f r(v.x * M[0] + v.y * M[4] + v.z * M[8] + M[12],
                    v.x * M[1] + v.y * M[5] + v.z * M[9] + M[13],
                    v.x * M[2] + v.y * M[6] + v.z * M[10] + M[14]);
            F(Vec3f, P, 0x50) = r;
            float rad = F(float, P, 0x5c);
            Vec3f c = F(Vec3f, P, 0x50);
            Vec3f lo(c.x - rad, c.y - rad, c.z - rad);
            F(Vec3f, P, 0x60) = lo;
            float rad2 = F(float, P, 0x5c);
            Vec3f c2 = F(Vec3f, P, 0x50);
            Vec3f hi(c2.x + rad2, c2.y + rad2, c2.z + rad2);
            F(Vec3f, P, 0x6c) = hi;
        }
    }
    fn_801BCE44(0x1d);
}
