#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=1,0x920000ac=2,0x9200007c=0,0x92300000=2,0x92300048=7,0x9230004c=0x3f800000,0x92300050=0,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=0,0x920000ac=2,0x9200007c=0,0x92300000=0,0x92300048=7,0x9230004c=0x40000000,0x92300050=0,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=0,0x920000ac=2,0x9200007c=0,0x92300000=0,0x92300048=7,0x9230004c=0x00000000,0x92300050=1,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=0,0x920000ac=2,0x9200007c=1,0x92300000=3,0x92300048=7,0x9230004c=0x40000000,0x92300050=0,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92300000,0x920000a8=0,0x920000ac=1,0x9200007c=1,0x92300000=3,0x92300048=7,0x9230004c=0x40000000,0x92300050=0,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x0,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=1,0x920000ac=2,0x9200007c=0,0x92300000=1,0x92300048=7,0x9230004c=0x40000000,0x92300050=0,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x0 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=0,0x920000ac=2,0x9200007c=0,0x92300000=0,0x92300048=7,0x9230004c=0x40000000,0x92300050=0,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000,V@00003100=0x92500000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0x92300000,0x920000a4=0x92310000,0x920000a8=0,0x920000ac=2,0x9200007c=0,0x92300000=4,0x92300048=7,0x9230004c=0x40000000,0x92300050=1,0x92300054=0x3f000000,0x92300064=0,0x92300068=0x92310000,0x92310064=0x92300000,0x92310068=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@00003000=1000 PPC_POKE=0x92000000=0x92100000,0x920000a0=0,0x92100060=0x92110000,0x92110048=0,0x9211004c=0x3000,0x92110060=0,0x92110064=0x3100,0x92500028=0x92510000,0x92510010=0,0x92510014=0x5100,0x92510040=0,0x92510044=0x5700,0x9200005c=0x92520000,0x92520010=0,0x92520014=0x5200
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
#include "game/vtab.h"
struct Snd {
    char d[0x28];
    VS1(a) virtual void Play(); VS5(b) virtual void SetVolume(float v, float time);
};
struct Gx { S32 a, b; Gx(S32 x, S32 y) { a = x; b = y; } };
struct Ob {
    char pad[0x60];
    VS8(a) virtual unsigned S8();   // unsigned: the original converts it with the unsigned magic double
    VS2(b) virtual Snd* Make(char* name, Gx* g, int loop, int stream);
};
struct Fade {
    F32 val, start;
    VS1(a) virtual void Start(float now); virtual float Eval(float t);
};
struct FadeOut : Fade {
    F32 fc, len;
    void SetLen(float l) { len = l; }
    void Go(float now) { Start(now); }
};
struct Req {
    S32 kind; char name[0x44]; S32 delay; F32 fade; S32 loop; F32 vol; S32 i58, i5c, i60; GP(Req) prev; GP(Req) next;
};
struct L {
    GP(Req) head; GP(Req) tail; S32 owns; S32 count;
    void Unlink(Req* n) {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
    }
    void Delete(Req* n) {
        Unlink(n);
        if (owns) delete n;
        else { n->prev = 0; n->next = 0; }
        count--;
    }
    void Remove(Req* n) {
        Unlink(n);
        n->prev = 0;
        n->next = 0;
        count--;
    }
    void Add(Req* n) {
        if (!head) {
            head = tail = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = 0;
            n->prev = tail;
            tail->next = n;
            tail = n;
        }
        count++;
    }
};
struct O {
    GP(Ob) ob; char pad[0x48]; F32 f4c; S32 mode; FadeOut in, out; S32 keep; GP(Snd) snd;
    char pad3[0xc]; S32 i90, i94, i98, i9c; L l;
    float Now() { return (float)ob->S8() * 0.001f; }
};
extern "C" {
extern S32 lbl_804070BC;
void fn_80260B6C(O*);
}
static inline float Abs(float f) { return __builtin_fabs(f); }
extern "C" int fn_80260CC8(O* o)
{
    Req* r = o->l.head;
    if (!r) return o->ob->S8() + 30000;
    int add;
    if (r->kind == 2) {
        add = r->delay;
    } else {
        o->f4c = 1.0f;
        o->i90 = r->i58;
        o->i94 = r->i5c;
        o->i98 = r->i60;
        Gx g(lbl_804070BC, 22050);
        o->i9c = 0;
        o->snd = 0;
        if (r->kind == 0) {
            o->snd = o->ob->Make(r->name, &g, r->loop, 0);
        } else if (r->kind == 1) {
        } else if (r->kind == 3) {
            o->snd = o->ob->Make(r->name, &g, r->loop, 1);
        }
        if (!o->snd) {
            add = 5000;
        } else {
            if (Abs(r->fade) < 0.0000001f) {
                o->mode = 2;
                add = 100;
            } else {
                o->mode = 0;
                o->in.SetLen(r->fade);
                o->in.Go(o->Now());
                add = 30;
            }
            fn_80260B6C(o);
            o->snd->SetVolume(r->vol, 1.0f);
            o->snd->Play();
        }
    }
    if (r->loop == 0) {
        if (o->keep == 0) {
            o->l.Delete(r);
        } else {
            o->l.Remove(r);
            o->l.Add(r);
        }
    }
    return o->ob->S8() + add;
}
