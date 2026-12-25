// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void SceneMgr__DetachInstance(void*, int);
void Heap_DeleteArray(void*);
void Heap_Delete(void*);
int MemFree(void*);
void fn_802EA61C(void*, int);
void ProcModel__Destroy(void*, int);
void SwooshStreak__DestroyResource(void*, int);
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
extern "C" void WaterMesh__Destroy(WaterMesh* w, int flags)
{
    w->vt = lbl_8038B490;
    if (w->geometry) SceneMgr__DetachInstance(w->geometry, 0);
    if (w->f90) Heap_DeleteArray(w->f90);
    if (PORT_F(GP(void), w, 0x370)) Heap_DeleteArray(PORT_F(GP(void), w, 0x370));
    if (w->geometry) {
        if (w->geometry->data) MemFree(w->geometry->data);
    }
    if (w->fcc) MemFree(w->fcc);
    if (w->geometry) MemFree(w->geometry);
    if (PORT_F(GP(void), w, 0x11c)) MemFree(PORT_F(GP(void), w, 0x11c));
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
    ProcModel__Destroy(w->model, 2);
    SwooshStreak__DestroyResource(w->fac, 2);
    w->vt = lbl_80384500;
    if (flags & 1) Heap_Delete(w);
}
