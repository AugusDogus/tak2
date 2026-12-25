// ppcdiff-plain: off random words are taken as child offsets and record counts (endless recursion / loops); steered trees below (offsets are stored little-endian, the function swaps them)
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000010=0x00020000,0x81000014=0,0x81000018=0,0x8100001c=0,0x81000020=0x00010000,0x81000024=0x02000000,0x81000210=0,0x81000214=0,0x81000218=0,0x8100021c=0,0x81000220=0,0x81000224=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000010=0,0x81000014=0x00020000,0x81000018=0x00030000,0x8100001c=0x00040000,0x81000020=0,0x81000024=0,0x81000210=0,0x81000214=0,0x81000218=0,0x8100021c=0,0x81000220=0,0x81000224=0,0x81000310=0,0x81000314=0,0x81000318=0,0x8100031c=0,0x81000320=0,0x81000324=0,0x81000410=0,0x81000414=0,0x81000418=0,0x8100041c=0,0x81000420=0x00010000,0x81000424=0x01000000 PPC_CMPVALS=1
// ppcdiff-plain: off random words are taken as child offsets and record counts (endless recursion / loops); steered trees below (offsets are stored little-endian, the function swaps them)
#include "port/types.h"
static inline F32 Swap(F32 in)
{
    F32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline S32 Swap(S32 in)
{
    S32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline U32 Swap(U32 in)
{
    U32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline U16 Swap(U16 in)
{
    U16 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[1];
    o[1] = i[0];
    return out;
}
template <class T> static inline void SwapAt(T* p) { *p = Swap(*p); }
struct Tri { char d[0x5c]; };
struct Node {
    F32 x0, y0, x1, y1;
    S32 child[4];
    S32 tris;
    U32 n;
};
extern "C" void fn_80231084(Tri*);
// Byte-swaps a quadtree node and turns its offsets into pointers, recursively.
extern "C" void fn_80230E14(Node* o)
{
    o->x0 = Swap(o->x0);
    o->y0 = Swap(o->y0);
    o->x1 = Swap(o->x1);
    o->y1 = Swap(o->y1);
    for (int i = 0; i < 4; i++) SwapAt(&o->child[i]);
    o->tris = Swap(o->tris);
    o->n = Swap(o->n);
    if (o->tris) {
        o->tris = (int)PORT_ADDR(o) + o->tris;
        for (unsigned i = 0; i < o->n; i++) fn_80231084(&PORT_PTR(Tri, o->tris)[i]);
    }
    if (o->child[0]) {
        o->child[0] = (int)PORT_ADDR(o) + o->child[0];
        fn_80230E14(PORT_PTR(Node, o->child[0]));
    }
    if (o->child[1]) {
        o->child[1] = (int)PORT_ADDR(o) + o->child[1];
        fn_80230E14(PORT_PTR(Node, o->child[1]));
    }
    if (o->child[2]) {
        o->child[2] = (int)PORT_ADDR(o) + o->child[2];
        fn_80230E14(PORT_PTR(Node, o->child[2]));
    }
    if (o->child[3]) {
        o->child[3] = (int)PORT_ADDR(o) + o->child[3];
        fn_80230E14(PORT_PTR(Node, o->child[3]));
    }
}
