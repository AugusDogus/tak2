#include "port/types.h"
struct Self { char d[0xc];
    virtual int Check(void*, int);
};
struct Obj { char d[0x60];
    virtual ~Obj();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual int Make(void*, void*, int);
};
struct Ent { S32 off; S32 size; S32 i8; S32 res; };
struct Tab { char pad[8]; S32 count; char pad2[8]; GP(Ent) ents; char pad3[8]; S32 base; };
struct Hdr { S32 magic; S32 ver; char pad[0x18]; S32 f20; };
extern "C" void LoadIdleCallback(void);
struct ThisT { GP(Obj) o; char pad[4]; GP(Tab) tab; };
extern "C" int SoundBank__LoadFromImage(Self* self, Hdr* h)
{
    ThisT* t = (ThisT*)self;
    if (h->magic != 0x534d4f44 || h->ver != 0x1004) return 0;
    if (!self->Check(h, h->f20)) return 0;
    for (int i = 0; i < t->tab->count; i++) {
        LoadIdleCallback();
        Ent* e = t->tab->ents;
        int r = t->o->Make(self, (char*)h + t->tab->base + e[i].off, e[i].size);
        t->tab->ents[i].res = r;
    }
    return 1;
}
