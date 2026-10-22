#include "port/types.h"
struct V3 { S32 x, y, z; };
struct Rec { V3 a; V3 b; unsigned char c0, c1, c2, c3; F32 f; U16 h; S16 s22; };
struct Ent { V3 a; V3 b; unsigned char c0, c1, c2, c3; F32 f; U16 h; char pad[2]; };
struct O { char pad[0xc]; S32 f0c; S32 p10; GP(Ent) arr; S32 n; char slots[1]; };
extern "C" void* __builtin_vec_new(unsigned);
extern "C" {
extern char lbl_8038A028[];
U16* fn_80274F60(int, char*, int, int);
Rec* fn_80275B34(U16*, int);
void fn_8029F1D4(int);
void fn_802EE180(void*, int, int);
}
extern "C" int fn_802EC5F4(O* o, int key, int last)
{
    U16* t = fn_80274F60(0x608, lbl_8038A028, key, 0);
    if (t) {
        o->n = t[0];
        unsigned n = t[0];
        Ent* arr = (Ent*)__builtin_vec_new(n * 0x24);
        o->arr = arr;
        unsigned i = 0;
        int off = 0;
        if (i < t[0]) {
            do {
                Rec* r = fn_80275B34(t, i);
                if (r) {
                    Ent* e = (Ent*)((char*)o->arr + off);
                    e->a = r->a;
                    o->arr[off / 0x24].b = r->b;
                    ((Ent*)((char*)o->arr + off))->h = r->h;
                    ((Ent*)((char*)o->arr + off))->f = r->f;
                    ((Ent*)((char*)o->arr + off))->c0 = r->c0;
                    ((Ent*)((char*)o->arr + off))->c1 = r->c1;
                    ((Ent*)((char*)o->arr + off))->c2 = r->c2;
                    ((Ent*)((char*)o->arr + off))->c3 = r->c3;
                    last = r->s22;
                }
                i++;
                off += 0x24;
            } while (i < t[0]);
        }
        fn_8029F1D4(o->f0c);
        int k = 0;
        int aoff = 0;
        char* s = o->slots + 0;
        s = (char*)o + 0x1c;
        do {
            Ent* e = (Ent*)((char*)o->arr + aoff);
            k++;
            fn_802EE180(s, last, (short)e->h);
            s += 4;
            aoff += 0x24;
        } while (k <= 9);
    }
    return 1;
}
