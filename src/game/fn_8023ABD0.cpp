#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801BD5C4=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
extern "C" void* __builtin_new(unsigned);
struct Nd { unsigned char type; };
struct Pr { GP(Nd) a; S32 b; };
struct Sb { char pad[0x78]; S32 f78; S32 f7c; char pad2[0xb0 - 0x80]; char b0[0x18]; S32 c8; char pad3[0x1a8 - 0xcc]; GP(Nd) f1a8; S32 f1ac; char pad4[0x1c0 - 0x1b0]; S32 f1c0; };
struct Q { char pad[0xc]; GP(Sb) s; };
struct O2 { char pad[0x80]; GP(Sb) sb; char pad1[0xa4 - 0x84]; GP(Q) q; char pad2[0x11c - 0xa8]; S32 f11c; };
extern "C" {
void fn_8023AD9C(O2*);
int fn_801BD5C4(Pr*, Sb*, void*, int);
void fn_8029AEA0(Sb*, int, int);
void fn_802806DC(Sb*, void*);
Q* fn_8028016C(void*, int, Sb*);
int fn_802802C4(Q*, Nd*, O2*);
}
extern "C" int fn_8023ABD0(O2* o, Pr* p)
{
    if (!p)
        return 0;
    int cnt = 0;
    fn_8023AD9C(o);
    Pr t = *p;
    if (t.a && t.a->type == 0x11) {
        t.a = 0;
        cnt++;
    }
    int found = 0;
    if (t.a != 0 || t.b != 0) {
        if (!fn_801BD5C4(&t, o->sb, (char*)o->sb + 0xb0, 0))
            return 0;
        o->sb->c8 = (int)o;
        found = 1;
        fn_8029AEA0(o->sb, 0, 0);
    }
    int pos = cnt > 0;
    if (found == 0) {
        if (cnt == 0)
            return 0;
        fn_802806DC(o->sb, (char*)o->sb + 0xb0);
        o->sb->c8 = (int)o;
    }
    if (pos) {
        void* mem = __builtin_new(0x14);
        o->q = fn_8028016C(mem, cnt, o->sb);
        Nd* n = p->a;
        if (n && n->type == 0x11) {
            if (!fn_802802C4(o->q, n, o))
                return 0;
        }
        o->sb->f78 = o->q->s->f78;
    }
    o->sb->f1a8 = p->a;
    o->sb->f1ac = p->b;
    o->sb->f1c0 = o->sb->f7c;
    o->f11c = 0;
    return 1;
}
