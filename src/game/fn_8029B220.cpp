// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
struct Flg { unsigned w0; char pad[0x10]; unsigned fl; };
struct Ent { Ent* next; int key; char pad[0x2c8]; int f2d0x; };
struct Rec { Rec* next; int key; char pad[0x2c8]; Flg* o; int tab; char pad2[0x50]; int f328; };
struct G { char pad[0x10]; Rec* head; char pad2[0x1c]; int on; };
struct Tgt { unsigned w0; char pad[0x404]; int f408; };
struct Host { char pad[0x94]; struct { char pad[0x18]; Tgt* t; }* p; };
struct Pt { Host* h; char pad[0x10]; unsigned fl; };
struct Sub { char pad[0x88]; int f88; };
extern "C" {
extern G lbl_803D6A08;
extern Rec* lbl_803D6A18[];
extern unsigned lbl_803C5D1C[];
Rec* fn_8029ABE0(int);
int fn_8029ADF4(Host*, int);
Sub* fn_80275B34(int, int);
Pt* fn_8029BA24(void);
void fn_80281F80(void*, Pt*);
}
extern "C" int fn_8029B220(Host* a, int b, int c)
{
    Rec* n;
    if (!lbl_803D6A08.on)
        return 0;
    if (c) {
        Rec* n = fn_8029ABE0(c);
        if (!n)
            return 0;
        if (n->f328 == 0) {
            if (n->o == 0)
                return 0;
            if (fn_8029ADF4(a, c) == 0) {
                void* obj = n->o;
                if (b != -1)
                    obj = (void*)fn_80275B34(n->tab, b)->f88;
                Pt* t = fn_8029BA24();
                t->h = a;
                t->fl &= ~3u;
                fn_80281F80(obj, t);
                Tgt* p = a->p->t;
                if (p) {
                    if ((p->w0 & lbl_803C5D1C[1]) == lbl_803C5D1C[0])
                        p->f408 = b;
                }
            }
        }
        return 1;
    }
    for (n = lbl_803D6A08.head; n; n = n->next) {
        if (n->o)
            n->o->fl &= ~0x10000000u;
    }
    int ok = 1;
    for (n = lbl_803D6A08.head; n; n = n->next) {
        if (n->o) {
            if (!(n->o->fl & 0x10000000)) {
                if (!fn_8029B220(a, b, n->key))
                    ok = 0;
                n->o->fl |= 0x10000000;
            }
        }
    }
    return ok;
}
