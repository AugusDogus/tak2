#include "port/types.h"
extern "C" void* __builtin_new(unsigned);
extern "C" {
extern S32 lbl_80383EF0[];
extern const F32 lbl_80383EF8[];
extern const F32 lbl_80383EFC[];
extern const F32 lbl_80383F00[];
void* memset(void*, int, unsigned int);
void* fn_802C0BCC(void*);
void* fn_802BD850(void*);
void fn_802C0C28(void*, int, int, void*);
void fn_802BD944(void*, int);
void fn_802BDD68(void*, void*);
void fn_802BDA0C(void*, void*, int);
void fn_802C0C7C(void*);
void fn_802C0E3C(void*);
}
struct Vb { char pad[0x24]; S32 stride; char pad2[0x2c - 0x28]; GP(char) data; char pad3[0x44 - 0x30]; S32 off; };
struct Obj { GP(Vb) vb; };
struct O { char pad[0x344]; GP(Obj) a; GP(void) b; };
extern "C" void fn_8029C6AC(O* o)
{
    if (o->a == 0) {
        o->a = (Obj*)fn_802C0BCC(__builtin_new(4));
        o->b = fn_802BD850(__builtin_new(0x1c));
        int buf[8];
        memset(buf, 0, 0x20);
        buf[0] = 2;
        fn_802C0C28(o->a, 4, 1, buf);
        fn_802BD944(o->b, 0);
        fn_802BDD68(o->b, o->a);
        int name[2];
        name[0] = lbl_80383EF0[0];
        name[1] = lbl_80383EF0[1];
        fn_802BDA0C(o->b, name, 4);
        fn_802C0C7C(o->a);
        float k0 = lbl_80383EF8[0];
        float k1 = lbl_80383EFC[0];
        float k2 = lbl_80383F00[0];
        Vb* v = o->a->vb;
        *(F32*)(v->data + v->off) = k0;
        ((F32*)(v->data + v->off))[1] = k0;
        v = o->a->vb;
        *(F32*)(v->data + (v->stride + v->off)) = k1;
        ((F32*)(v->data + v->stride + v->off))[1] = k0;
        v = o->a->vb;
        *(F32*)(v->data + (v->stride * 2 + v->off)) = k0;
        ((F32*)(v->data + v->stride * 2 + v->off))[1] = k1;
        v = o->a->vb;
        *(F32*)(v->data + (v->stride * 3 + v->off)) = k1;
        ((F32*)(v->data + v->stride * 3 + v->off))[1] = k1;
        v = o->a->vb;
        ((F32*)v->data)[0] = k2;
        ((F32*)v->data)[2] = k2;
        ((F32*)v->data)[1] = k2;
        v = o->a->vb;
        *(F32*)(v->data + v->stride) = k1;
        ((F32*)(v->data + v->stride))[2] = k2;
        ((F32*)(v->data + v->stride))[1] = k2;
        v = o->a->vb;
        *(F32*)(v->data + v->stride * 2) = k2;
        ((F32*)(v->data + v->stride * 2))[2] = k2;
        ((F32*)(v->data + v->stride * 2))[1] = k1;
        v = o->a->vb;
        *(F32*)(v->data + v->stride * 3) = k1;
        ((F32*)(v->data + v->stride * 3))[2] = k2;
        ((F32*)(v->data + v->stride * 3))[1] = k1;
        fn_802C0E3C(o->a);
    }
}
