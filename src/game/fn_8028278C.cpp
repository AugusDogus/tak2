#include "port/types.h"
struct Ent { S16 id; char pad[0x26]; };
struct Rec { char pad[4]; unsigned char count; char pad1; Ent e[1]; };
struct Nd { GP(Nd) next; GP(Rec) r; S32 i8; S32 ic; };
struct O {
    char pad[0x54]; GP(char) p54; S32 i58; S32 i5c; char pad1[4]; S32 i64; char pad2[0xc];
    S32 i74; GP(Nd) list; char pad3[0xc]; GP(char) p88; char pad4[4]; GP(char) p90; char pad5[4]; U32 n98; GP(GP(char)) p9c;
};
extern "C" {
extern S32 gGfxContext;
int fn_802B7EE4(void);
Rec* dblGetItem(int, int);
int fn_802BD1B0(int, Rec*, int, int, O*);
int fn_802BCDF0(int, Rec*, int, O*);
int TexBind__TestFlags(U16, int);
int Database__RegisterRecord(O*, int, int, int, int, int, int);
}
extern "C" void fn_8028278C(O* o, int a, int b)
{
    o->i5c = 0;
    o->i58 = 0;
    o->i64 = fn_802B7EE4();
    if (o->i74) {
        o->list = (Nd*)((char*)o + (int)(Nd*)o->list);
        for (Nd* n = o->list; n; n = n->next) {
            if (n->next) n->next = (Nd*)((char*)n + (int)(Nd*)n->next);
            if ((int)(Rec*)n->r & 0xff000000) n->r = dblGetItem(b, (int)(Rec*)n->r);
            else n->r = dblGetItem(a, (int)(Rec*)n->r);
            if (n->i8 != -1) {
                if (n->i8 & 0xff000000) n->i8 = (int)dblGetItem(b, n->i8);
                else n->i8 = (int)dblGetItem(a, n->i8);
                n->ic = fn_802BD1B0(gGfxContext, n->r, n->i8, 1, o);
            } else {
                n->ic = fn_802BCDF0(gGfxContext, n->r, 1, o);
                n->i8 = 0;
            }
            Ent* e = n->r->e;
            for (int i = 0; i < n->r->count; i++, e++) {
                if (TexBind__TestFlags(e->id, 4)) Database__RegisterRecord(o, 9, e->id, 0, 0, 0, 0);
                if (TexBind__TestFlags(e->id, 0x10)) Database__RegisterRecord(o, 9, e->id, 1, 0, 0, 0);
            }
        }
    } else
        o->list = 0;
    o->p54 = (char*)o + (int)(char*)o->p54;
    o->p88 = (char*)o + (int)(char*)o->p88;
    o->p90 = (char*)o + (int)(char*)o->p90;
    o->p9c = (GP(char)*)((char*)o + (int)(GP(char)*)o->p9c);
    for (unsigned i = 0; i < o->n98; i++) o->p9c[i] = (char*)o + (int)(char*)o->p9c[i];
}
