#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=2
#include "game/vtab.h"
extern "C" void* memset(void*, int, unsigned);
template <class T> inline void Destroy(T* x) { if (x) delete x; }
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(data[0]));
        count = 0;
    }
};
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    int Count() const { return r->count; }
    GP(T)& Get(int k) const { return r->At(k); }
    void Clear()
    {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) Destroy((T*)r->At(i));
        }
        r->Clear();
    }
};
struct Alias { GP(Alias) next; };
struct Entry { GP(Entry) next; char d[0x60]; virtual int s0(); virtual void v1(); virtual void v2(); virtual ~Entry(); };
// A playing sound in the bank's list.
struct Sound {
    char pad[0x34];
    GP(Sound) prev;
    GP(Sound) next;
    VS4(a) virtual ~Sound();
};
struct SoundList {
    GP(Sound) head;
    GP(Sound) tail;
    S32 owns;
    S32 count;
    void Remove(Sound* n)
    {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (owns) delete n;
        else { n->prev = 0; n->next = 0; }
        count--;
    }
};
struct Device {
    char pad[0x60];
    VS8(a) VS1(b) virtual void Commit();
    VS6(c) virtual void Reset();
    VS8(d) VS5(e) virtual void Step(float t, int now);
};
struct Channel { char d[0xcc]; };
struct Bank {
    Channel music;
    char ambience[0x180 - 0xcc];
    GP(Device) device;
    S32 paused;
    RingRef<Entry> entries;
    RingRef<Alias> aliases;
    char pad198[0x20];
    GP(Alias) freeAliases;
    char pad1bc[0xc];
    SoundList sounds;
};
extern "C" {
int fn_802602B8(void*, float);
void fn_80260484(void*);
int fn_80264B90(Sound*);
int fn_80264BA4(Sound*);
int fn_80264B0C(Sound*);
void fn_8025DA3C(Bank*, Entry*);
int fn_8026A5A0(void);
}
static inline void Free(Bank* o, Alias* a) { if (a) { a->next = o->freeAliases; o->freeAliases = a; } }
// Stops both music channels and the finished sounds; unless keep is set, also drops every sound, alias and entry.
extern "C" void fn_8025B694(Bank* o, int keep)
{
    fn_802602B8(&o->music, 0.0f);
    fn_80260484(&o->music);
    fn_802602B8(o->ambience, 0.0f);
    fn_80260484(o->ambience);
    Sound* next;
    for (Sound* s = o->sounds.head; s; s = next) {
        next = s->next;
        if (fn_80264B90(s) || fn_80264BA4(s)) o->sounds.Remove(s);
        else fn_80264B0C(s);
    }
    if (!keep) {
        for (Sound* s = o->sounds.head; s; s = o->sounds.head) o->sounds.Remove(s);
        int i;
        for (i = 0; i < o->aliases.Count(); i++) Free(o, o->aliases.Get(i));
        o->aliases.Clear();
        for (i = 0; i < o->entries.Count(); i++) fn_8025DA3C(o, o->entries.Get(i));
        o->entries.Clear();
        if (o->device) o->device->Reset();
        fn_8026A5A0();
    }
    if (o->device) {
        o->device->Step(0.0f, 1);
        if (o->device) o->device->Commit();
    }
}
