#include "port/types.h"
struct Ent { U16 id; char pad[0x26]; };
struct Rec { char pad[4]; unsigned char count; char pad1; Ent e[1]; };
struct Nd { S32 next; GP(Rec) r; S32 i8; S32 ic; };
struct O { char pad[0x54]; S32 i54; S32 i58; S32 i5c; char pad1[4]; S32 i64; char pad2[0xc]; S32 i74; S32 i78; char pad3[0xc]; S32 i88; char pad4[4]; S32 i90; char pad5[4]; U32 i98; GP(S32) p9c; };
extern "C" {
extern S32 lbl_804058E4;
int fn_802B7EE4(void);
int fn_80275B34(int, int);
int fn_802BD1B0(int, int, int, int, O*);
int fn_802BCDF0(int, int, int, O*);
int fn_802BF53C(int, int);
void fn_80272F38(O*, int, int, int, int, int, int);
}
extern "C" void fn_8028278C(O* o, int a, int b)
{
    o->i58 = 0;
    o->i5c = 0;
    o->i64 = fn_802B7EE4();
    if (o->i74 == 0) {
        o->i78 = 0;
    } else {
        Nd* n = (Nd*)(o->i78 + (int)o);
        o->i78 = (int)n;
        if (n) do {
            if (n->next) n->next += (int)n;
            int v = (int)n->r;
            n->r = (Rec*)fn_80275B34((v & 0xff000000) ? b : a, v);
            int v2 = n->i8;
            if (v2 == -1) {
                n->ic = fn_802BCDF0(lbl_804058E4, (int)n->r, 1, o);
                n->i8 = 0;
            } else {
                n->i8 = fn_80275B34((v2 & 0xff000000) ? b : a, v2);
                n->ic = fn_802BD1B0(lbl_804058E4, (int)n->r, n->i8, 1, o);
            }
            for (int i = 0; i < n->r->count; i++) {
                int id = n->r->e[i].id;
                if (fn_802BF53C(id, 4)) fn_80272F38(o, 9, (short)id, 0, 0, 0, 0);
                if (fn_802BF53C(id, 0x10)) fn_80272F38(o, 9, (short)id, 1, 0, 0, 0);
            }
            n = (Nd*)n->next;
        } while (n);
    }
    int t54 = o->i54 + (int)o;
    int t88 = o->i88 + (int)o;
    int t90 = o->i90 + (int)o;
    int t9c = (int)o->p9c + (int)o;
    o->i54 = t54;
    o->i88 = t88;
    o->i90 = t90;
    o->p9c = (S32*)t9c;
    for (unsigned i = 0; i < o->i98; i++) o->p9c[i] += (int)o;
}
