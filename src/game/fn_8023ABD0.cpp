#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801BD5C4=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
struct Geo { unsigned char type; };
struct Def { GP(Geo) geo; S32 lods; };
struct Inst {
    char pad[0x78];
    S32 f78, f7c;
    char pad2[0xb0 - 0x80];
    char data[0x18];
    S32 owner;
    char pad3[0x1a8 - 0xcc];
    Def def;
    char pad4[0x1c0 - 0x1b0];
    S32 f1c0;
};
struct Extra { char pad[0xc]; GP(Inst) arr; };
struct Obj { char pad[0x80]; GP(Inst) inst; char pad1[0xa4 - 0x84]; GP(Extra) extra; char pad2[0x11c - 0xa8]; S32 f11c; };
extern "C" {
void* __builtin_new(unsigned);
void fn_8023AD9C(Obj*);
int fn_801BD5C4(Def*, Inst*, void*, int);
void fn_8029AEA0(Inst*, int, int);
void fn_802806DC(Inst*, void*);
Extra* fn_8028016C(void*, int, Inst*);
int fn_802802C4(Extra*, Geo*, Obj*);
}
// Creates the render instance of an object from its definition; 0 when there is nothing to show.
extern "C" int fn_8023ABD0(Obj* o, Def* d)
{
    if (!d) return 0;
    int extra = 0;
    fn_8023AD9C(o);
    Geo* g = 0;
    Def t = *d;
    while (t.geo && t.geo->type == 0x11) {
        extra++;
        t.geo = 0;
    }
    int found = 0;
    if (t.geo || t.lods) {
        if (!fn_801BD5C4(&t, o->inst, o->inst->data, 0)) goto fail;
        o->inst->owner = (int)o;
        found = 1;
        fn_8029AEA0(o->inst, 0, 0);
    }
    while (g) {
        if (g->type != 0x11) found++;
        else extra++;
    }
    if (!found) {
        if (!extra) {
        fail:
            return 0;
        }
        fn_802806DC(o->inst, o->inst->data);
        o->inst->owner = (int)o;
    }
    if (extra > 0) {
        o->extra = fn_8028016C(__builtin_new(0x14), extra, o->inst);
        g = d->geo;
        while (g && g->type == 0x11) {
            if (!fn_802802C4(o->extra, g, o)) goto fail;
            break;
        }
        o->inst->f78 = o->extra->arr->f78;
    }
    o->inst->def = *d;
    o->inst->f1c0 = o->inst->f7c;
    o->f11c = 0;
    return 1;
}
