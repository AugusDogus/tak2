#include "port/types.h"
extern "C" {
extern char lbl_8037E1A8[], lbl_8037E188[], lbl_8037E0B8[], CMover__vtable[];
extern char kClass_Mover[];
int fn_801E2090(void* o, void* t);
void* Heap_NewArray(unsigned n);   // operator new[]
}
struct V3 { F32 x, y, z; };
struct List {
    GP(void) data;
    S32 n, a, cap, b, c;
    void Init(int k) {
        data = Heap_NewArray(k * 4);
        n = 0;
        a = k;
        cap = k;
        b = 0;
        c = 0;
    }
};
struct O {
    char p0[0x30];
    GP(char) v30;
    char p1[0x128-0x34];
    S32 f128;
    char p2[0x190-0x12c];
    GP(char) v190;
    char p3[0x1ac-0x194];
    GP(char) v1ac;
    char p4[0x4ac-0x1b0];
    GP(char) v4ac;
    char p5[0x4ec-0x4b0];
    F32 f4ec;
    char p6[0x51c-0x4f0];
    S32 f51c, f520;
    char p7[0x538-0x524];
    S32 f538;
    char p8[0x574-0x53c];
    S32 f574, f578, f57c, f580, f584, f588;
    char p9[0x5a4-0x58c];
    List list;
    V3 v;
};
// Constructor: base init, tables, a growable 8-entry array at +0x5a4 and the cleared state fields.
extern "C" char* CMover__ctor(O* o)
{
    fn_801E2090(o, kClass_Mover);
    o->f538 = 0;
    o->v190 = lbl_8037E1A8;
    o->v1ac = lbl_8037E188;
    o->v4ac = lbl_8037E0B8;
    o->f4ec = -9.8f;
    o->v30 = CMover__vtable;
    o->list.Init(8);
    o->f574 = 0;
    o->f578 = 0;
    V3* v = &o->v;
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    o->f51c = o->f538;
    o->f57c = 0;
    o->f588 = 0;
    o->f584 = 0;
    o->f128 = 0;
    o->f520 = 0;
    return (char*)o;
}
