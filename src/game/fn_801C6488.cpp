#include "port/types.h"
extern "C" {
void memset(void*, int, int);
void memcpy(void*, const void*, ...);
void memmove(void*, const void*, int);
}
inline void* operator new(unsigned, void* p) { return p; }
// Script variable: flags at +0, vptr at +4 (virtual dtor first).
struct Var {
    S32 flags;
    virtual ~Var();
};
struct Ring {
    GP(GP(Var)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 owns;
    Ring(int c, int g, int clr) {
        if (c) data = new Var*[c]; else data = 0;
        grow = g; count = 0; cap = c; owns = 0; clear = clr;
        if (clear && data) memset(data, 0, cap * 4);
    }
    int Count() const { return count; }
    int Wrap(int i) const { int n = count; while (i < 0) i += n; while (i >= n) i -= n; return i; }
 Var*& operator[](int i) { return data[i]; }
 Var*& At(int i) { i = Wrap(i); return (*this)[i]; }
    ~Ring() { if (data) delete data; }
    int Insert(int at, Var* const& v) {
        if (count == cap) {
            int old = count * 4;
            int bytes = (count + grow) * 4;
            GP(Var)* p = new Var*[count + grow];
            if (!p) return 0;
            if (data) {
                memcpy(p, data, old);
                if (data) delete data;
            }
            data = p;
            cap += grow;
            if (clear) memset((char*)p + old, 0, bytes - old);
        }
        GP(Var)* d = data + at;
        int n = count - at;
        if (n) memmove(d + 1, d, n * 4);
        *d = v;
        count++;
        return 1;
    }
    void Clear() {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    RingRef(int c, int g, int clr) { r = new Ring(c, g, clr); owns = 1; }
    int Count() const { return r->Count(); }
 Var*& Get(int i) const { return r->At(i); }
    ~RingRef() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) {
                Var* x = Get(i);
                if (x) delete x;
            }
        }
        r->Clear();
        delete r;
    }
};
// Variable group: name, kind, owned variables (+0x28) and sub-groups (+0x30).
struct Elem {
    char name[0x20];
    S32 kind;                            // +0x20
    GP(char) s24;
    RingRef items;                       // +0x28
    GP(Ring) subs;                          // +0x30
};
struct NamedVar : Var {
    virtual const char* Name();          // +0x10
};
extern "C" int fn_80190C20(const char*, const char*);   // stricmp
// Index of the variable called name in the group, -1 when missing.
extern "C" int fn_801C6488(Elem* e, const char* name)
{
    for (int i = 0; i < e->items.Count(); i++)
        if (!fn_80190C20(((NamedVar*)e->items.Get(i))->Name(), name)) return i;
    return -1;
}
