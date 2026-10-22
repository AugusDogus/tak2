#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D8C=1,0x803C5D4C=0,0x80405BFC=0xffffffff,a2+0x10=0xffffffff,a2+0x1fc=0x26,a1+0x708=1,a1+0x714=1,a2+0x4dc=0x47000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D8C=1,0x803C5D4C=0,0x80405BFC=0xffffffff,a2+0x10=0xffffffff,a2+0x1fc=0x1a,a1+0x708=1,a1+0x714=0,a2+0x4dc=0xc7000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D4C=0,0x80405BFC=0,a2+0x10=0,a1+0x720=1,a2+0x1fc=0xc2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D4C=0,0x80405BFC=0,a2+0x10=0,a1+0x720=0,a2+0x1fc=0xbb
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D4C=0,0x80405BFC=0,a2+0x10=0,a1+0x720=0,a2+0x1fc=0xc2
// ppcdiff-sweep: poke=a1+0x6f8 PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=0,a1+0x738=1,a1+0x768=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D8C=0,0x80405BFC=0xffffffff,a2+0x10=0xffffffff,a1+0x70c=1
// ppcdiff-sweep: poke=a2+0x1fc PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D8C=1,0x803C5D4C=0,0x80405BFC=0xffffffff,a2+0x10=0xffffffff
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x803C5D8C=1,0x803C5D4C=1,0x80405BFC=0xffffffff,a2+0x10=0xffffffff
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5DA0=0,0x803C5D60=0,0x803C5D90=0,0x803C5D50=0,0x803C5D9C=1,0x803C5D5C=1,0x80405BFC=0,a2+0x10=0
// ppcdiff-sweep: poke=0x92610000 PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5D9C=0,0x803C5DA0=0,a2+0x34c=0x92600000,0x92600000=0x92610000,a1+0x730=1,a1+0x740=1,a1+0x750=8,a1+0x728=1
// ppcdiff-sweep: poke=0x92610000 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5D9C=0,0x803C5DA0=0,a2+0x34c=0x92600000,0x92600000=0x92610000,a1+0x730=0,a1+0x740=0,a1+0x728=0,a1+0x710=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5D9C=0,0x803C5DA0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x73c=1,a1+0x4cc=0x40000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5D9C=0,0x803C5DA0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x73c=1,a1+0x4cc=0x40000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0,0x803C5D9C=0,0x803C5DA0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x73c=0,0x803C5CFC=0,0x803C5D00=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x73c=1,a1+0x4cc=0x40000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=a1+0x73c=1,a1+0x4cc=0x44fa0000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_803558D8[], lbl_803558DC[], lbl_803558E0[], lbl_803558E4[], lbl_803558E8[], lbl_803558EC[];   // 4.0 0.0 -1.0 1.5 3.0 1.0
extern char lbl_803C5CFC[], lbl_803C5D9C[], lbl_803C5D5C[], lbl_803C5D8C[], lbl_803C5D4C[];   // message type {value, mask}
extern char lbl_803D613C[], lbl_803D5340[], lbl_803558C4[];
extern S32 lbl_80405BFC;
void fn_8008D7F0(char*, char*);
void fn_8008F990(char*, int, Vec3f*);
void fn_8008F3E8(char*);
int fn_80190C20(char*, char*);
void fn_8020B464(char*, int, int, char*);
void fn_8008D518(char*);
void fn_80090034(char*);
void fn_80090BC4(char*);
void fn_80091754(char*);
void fn_801CA6EC(char*, int, int, char*, char*);
void fn_8008EC84(char*, char*, Vec3f*);
}
struct MT { S32 val, mask; };
static inline bool Hit(int m, char* t) { return (m & ((MT*)t)->mask) == ((MT*)t)->val; }

// Hit/damage message handler of an actor (this r, message m): picks the reaction from the message type
// (value/mask pairs lbl_803C5xxx), the actor's state flags and the message payload.
extern "C" void fn_8008BC8C(char* r, char* m) {
    if (F(int, r, 0x73c) != 0) {
        Vec3f* v = (Vec3f*)(r + 0x4cc);
        if ((*v * *v).Ref().Sum() > lbl_803558D8[0]) {
            fn_8008D7F0(r, r + 0x64);
            return;
        }
    }
    int t = F(int, m, 0);
    if (!Hit(t, lbl_803C5CFC)) return;
    if (Hit(t, lbl_803C5D9C)) {
        int k = F(int, F(char*, F(char*, m, 0x34c), 0), 0);
        if (k == -1) return;
        if (k == 0x36) {
            if (F(int, r, 0x730) == 0) return;
        } else if (k == 0x3b) {
            if (F(int, r, 0x740) == 0) return;
            if (F(int, r, 0x750) != 8) return;
        } else {
            if (F(int, r, 0x728) == 0) {
                if (F(int, r, 0x710) == 0) return;
                if (k != 0x3d) return;
            }
            Vec3f v = Vec3f(lbl_803558DC[0], lbl_803558E0[0], lbl_803558DC[0]);
            int c = F(int, r, 0x7b4) - 1;
            F(int, r, 0x7b4) = c;
            if (c > 0) {
                if (F(int, r, 0x6fc) != 0) fn_8008F990(r, 2, &v);
                if (F(int, r, 0x700) != 0) fn_8008F3E8(r);
                if (fn_80190C20(r + 0x1b8, lbl_803558C4) == 0) fn_8020B464(r, 0x200a3, 0, r);
            } else {
                if (F(int, r, 0x6fc) != 0) fn_8008F990(r, 4, &v);
                if (F(int, r, 0x700) != 0) {
                    if (F(int, r, 0x7b4) != 0) return;
                    fn_8008F3E8(r);
                } else {
                    fn_8008D7F0(r, (char*)&v);
                }
            }
            return;
        }
        fn_8008D7F0(r, lbl_803D613C);
        return;
    }
    if (Hit(t, lbl_803C5D5C)) {
        if (F(int, r, 0x738) != 1) return;
        unsigned k = F(int, r, 0x6f8) - 1;
        if (k > 5) {
            fn_8008D518(r);
            return;
        }
        Vec3f v = F(Vec3f, m, 0x64);
        fn_8008D7F0(r, (char*)&v);
        if (F(int, r, 0x768) != 1) return;
        int s = F(int, r, 0x6f8);
        if ((unsigned)(s - 1) <= 1) fn_80090034(r);
        else if ((unsigned)(s - 3) <= 1) fn_80090BC4(r);
        else if ((unsigned)(s - 5) <= 1) fn_80091754(r);
        return;
    }
    bool hitmask = (F(int, m, 0x10) & lbl_80405BFC) != 0;
    if (hitmask) {
        if (Hit(t, lbl_803C5D8C)) {
            if (F(int, r, 0x70c) == 0) return;
            char* snd = m ? m + 0x348 : 0;
            fn_801CA6EC(lbl_803D5340, 0x20036, 0, r, snd);
            Vec3f* pv = &F(Vec3f, m, 0x24c);
            float len = pv->Length();
            Vec3f v = Vec3f(lbl_803558DC[0], 0.0f, len * lbl_803558E4[0]);
            Vec3f w = v * F(Mtx33, m, 0x40);
            v = w;
            fn_8008D7F0(r, (char*)&v);
        } else if (Hit(t, lbl_803C5D4C)) {
            int k = F(int, m, 0x1fc);
            if (k != 0x26 && k != 0x1a) return;
            if (F(int, r, 0x708) == 0 && F(int, r, 0x714) == 0) return;
            char* snd = m ? m + 0x194 : 0;
            fn_801CA6EC(lbl_803D5340, 0x20036, 0, r, snd);
            float f = F(float, m, 0x4dc);
            if (!(f >= lbl_803558E8[0])) {
                if (F(int, r, 0x714) == 0) return;
            }
            Vec3f v = Vec3f(lbl_803558DC[0], 0.0f, f * lbl_803558E4[0]);
            Vec3f w = v * F(Mtx33, m, 0x40);
            v = w;
            fn_8008D7F0(r, (char*)&v);
        }
    } else if (Hit(t, lbl_803C5D4C)) {
        if (F(int, r, 0x720) != 0) {
            if (F(int, m, 0x1fc) != 0xc2) return;
            Vec3f row = Vec3f(F(float, m, 0x58), F(float, m, 0x5c), F(float, m, 0x60));
            Vec3f d = row;
            float l = d.Length();
            Vec3f n = d * (lbl_803558EC[0] / l);
            d = n;
            Vec3f out = d;
            fn_8008EC84(r, m + 0x34, &out);
        } else {
            if (F(int, m, 0x1fc) != 0xbb) return;
            char* snd = m ? m + 0x194 : 0;
            fn_801CA6EC(lbl_803D5340, 0x20036, 0, r, snd);
        }
    }
}
