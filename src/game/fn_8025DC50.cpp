// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=1,0x920000bc=4,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=1,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92201000=0x41424300,0x92201040=8,0x92201044=2,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9,0x92301048=0x44450000,0x92301088=4,0x9230108c=10
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=2,0x920000bc=2,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=2,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92300048=0x44450000,0x92300088=4,0x9230008c=10,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=3,0x920000bc=3,0x920000c0=4,0x920000c4=0,0x92200000=0x41424300,0x92200040=7,0x92200044=2,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92300048=0x44450000,0x92300088=4,0x9230008c=10,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=1 PPC_RETSEQ=V@93000108=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=0,0x920000bc=2,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=0,0x92200048=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x0,0x920000b8=0,0x920000bc=0,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=1,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=0 PPC_RETSEQ=V@93000108=0 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=0,0x920000bc=2,0x920000c0=2,0x920000c4=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=0,0x920000bc=1,0x920000c0=1,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=3,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92300048=0x44450000,0x92300088=4,0x9230008c=10,0x92300090=0x44450000,0x923000d0=5,0x923000d4=11,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-plain: off random sources return huge entry/record counts (step limit); the steered runs build the source, entries and the record array
#include "port/types.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};
struct SrcSub { char name[0x40]; S32 a40; S32 a44; };
struct SrcEntry { char name[0x40]; S32 id; S32 n; GP(SrcSub) subs; };
struct Source {
    char pad[0x60];
    VS8(a) VS8(b) VS8(c) VS7(d)
    virtual int Count();             // +0x100
    virtual SrcEntry* Get(int i);    // +0x108
};
struct Sub { S32 kind; char name[0x40]; S32 a44; char pad[0x88 - 0x48]; S32 a88; };
struct Rec { S32 w0; char name[0x40]; S32 id; S32 n; GP(Sub) subs; };
struct O { GP(Source) src; char pad[0xb0]; Array<Rec> recs; };
extern "C" char* fn_80191044(char*, const char*, int);
// Copies every entry of the source with its sub-entries into the record array.
extern "C" void fn_8025DC50(O* o)
{
    for (int i = 0; i < o->src->Count(); i++) {
        SrcEntry* e = o->src->Get(i);
        if (!e) return;
        PORT_TEMP0(Rec, rec);
        memset(&rec, 0, sizeof(Rec));
        fn_80191044(rec.name, e->name, 0x3f);
        rec.id = e->id;
        rec.n = e->n;
        if (rec.n > 0) {
            rec.subs = (Sub*)PORT_NEW_ARR(char, rec.n * sizeof(Sub));
            if (!rec.subs) return;
            memset(rec.subs, 0, rec.n * sizeof(Sub));
            Array<Rec>* recs = &o->recs;
            for (int k = 0; k < rec.n; k++) {
                Sub* d = &rec.subs[k];
                SrcSub* s = &e->subs[k];
                d->kind = 2;
                fn_80191044(d->name, s->name, 0x3f);
                d->a88 = s->a44;
                d->a44 = s->a40;
            }
            recs->Add(rec);
        }
    }
}
