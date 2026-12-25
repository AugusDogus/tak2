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
extern "C" char* strncpy(char*, const char*, int);
// Copies every entry of the source with its sub-entries into the record array.
extern "C" void fn_8025DC50(O* o)
{
    for (int i = 0; i < o->src->Count(); i++) {
        SrcEntry* e = o->src->Get(i);
        if (!e) return;
        PORT_TEMP0(Rec, rec);
        memset(&rec, 0, sizeof(Rec));
        strncpy(rec.name, e->name, 0x3f);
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
                strncpy(d->name, s->name, 0x3f);
                d->a88 = s->a44;
                d->a44 = s->a40;
            }
            recs->Add(rec);
        }
    }
}
