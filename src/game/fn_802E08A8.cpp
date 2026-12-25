// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void fn_8029B3C8(void*, int);
void fn_801BBA44(void*);
void fn_801BB9E0(void*);
void fn_801BAC74(void*);
void fn_802EA61C(void*, int);
void fn_802BD880(void*, int);
void fn_802C0BD8(void*, int);
extern char lbl_8038B490[];
extern char lbl_80384500[];
struct Str { char d[0x14]; };                       // destructor fn_802EA61C
struct Layer { char pad[0x1c]; Str a; Str b; char pad2[0x1c]; };
struct Geometry { S32 f0; GP(void) data; };
struct WaterMesh {
    GP(char) vt;
    char pad[0x8c - 4];
    GP(Geometry) geometry;
    GP(void) f90;
    char pad2[0xac - 0x94];
    char fac[4];
    char model[0xcc - 0xb0];
    GP(void) fcc;
    char pad3[0xec - 0xd0];
    Str s[3];
    char pad4[0x124 - 0x128 + 4];
};
}
#define LAYERS ((Layer*)((char*)w + 0x124))
extern "C" void fn_802E08A8(WaterMesh* w, int flags)
{
    w->vt = lbl_8038B490;
    if (w->geometry) fn_8029B3C8(w->geometry, 0);
    if (w->f90) fn_801BBA44(w->f90);
    if (PORT_F(GP(void), w, 0x370)) fn_801BBA44(PORT_F(GP(void), w, 0x370));
    if (w->geometry) {
        if (w->geometry->data) fn_801BAC74(w->geometry->data);
    }
    if (w->fcc) fn_801BAC74(w->fcc);
    if (w->geometry) fn_801BAC74(w->geometry);
    if (PORT_F(GP(void), w, 0x11c)) fn_801BAC74(PORT_F(GP(void), w, 0x11c));
    if (LAYERS) {
        Layer* l = LAYERS + 6;
        while (LAYERS != l) {
            l--;
            fn_802EA61C(&l->b, 2);
            fn_802EA61C(&l->a, 2);
        }
    }
    fn_802EA61C(&w->s[2], 2);
    fn_802EA61C(&w->s[1], 2);
    fn_802EA61C(&w->s[0], 2);
    fn_802BD880(w->model, 2);
    fn_802C0BD8(w->fac, 2);
    w->vt = lbl_80384500;
    if (flags & 1) fn_801BB9E0(w);
}
