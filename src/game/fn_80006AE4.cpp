#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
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
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g, int clr = 0)
    {
        data = PORT_NEW_ARR(T, c);
        count = 0;
        cap = c;
        grow = g;
        clearOnFree = clr;
        f14 = 0;
    }
    ~Array()
    {
        if (data) PORT_DELETE(data);
    }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
    T& operator[](int i) { return data[i]; }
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
#include "math/vec.h"
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { return Flags(v | o.v); }
    Flags operator&(const Flags& o) const { return Flags(v & o.v); }
};
extern "C" {
extern Flags kLayer1FBFFFFF, kLayer00400000;
extern char lbl_8034555C[], gDataPath[];
char* ts_PopString(void*, void*, S32*);
int strcasecmp(const char*, const char*);              // strcmp
int fn_801CBF50(void*, Array<GP(char)>*, const char*, int); // find all objects by name
char* fn_80099AD4(void*, int, Vec3f*, int);              // effect constructor
void CSimple_UpdateCollisionMask(void*);                                 // start effect
}
static inline char* Spawn(Vec3f pos) { return fn_80099AD4(::operator new(0x648), 0xd, &pos, -2); }
static inline void SetFlags(char* fx, const Flags& f) { F(Flags, fx, 0x37c) = f; }
// Script: spawn effect 0xd at every object named arg0.
extern "C" void Night4__SpawnManaForSectionFromBasename(void* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    Array<GP(char)>* objs = new Array<GP(char)>(8, 8);
    int n = 0;
    if (name && strcasecmp(name, lbl_8034555C)) n = fn_801CBF50(gDataPath, objs, name, 0);
    for (int i = 0; i < n; i++) {
        char* fx = Spawn(F(Vec3f, (*objs)[i], 0x0));
        Flags mask(0x04000012);
        Flags f;
        Flags all = kLayer1FBFFFFF | kLayer00400000;
        f = all & mask;
        F(Flags, fx, 0x37c) = f;
        CSimple_UpdateCollisionMask(fx);
    }
    if (objs) {
        objs->Clear();
        delete objs;
    }
    if (own && name) delete[] name;
}
