#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
extern "C" {
extern char lbl_803821D0[];              // sound channel vtable
int MusicStreamQueue__Construct(void*);                  // base constructor
int fn_8025FF6C(void*);                  // channel base constructor
void fn_8026014C(void*, const char*);     // names a channel
}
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
    void Wipe() { if (clearOnFree && data) memset(data, 0, cap * sizeof(T)); }
    Array(int c, int g)
    {
        data = PORT_NEW_ARR(T, c);
        cap = c;
        count = 0;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
    // Default capacity.
    Array(int g)
    {
        data = PORT_NEW_ARR(T, 8);
        cap = 8;
        count = 0;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
    Array(int c, int g, int own)
    {
        data = PORT_NEW_ARR(T, c);
        count = 0;
        cap = c;
        grow = g;
        clearOnFree = 0;
        f14 = own;
        Wipe();
    }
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
// Free-list pool: blocks of n nodes; the first word of a free node points to the next one.
template <class T> struct Pool {
    GP(T) head;
    S32 n;
    GP(Array<GP(T)>) blocks;
    S32 used;
    void SetUsed(int u) { used = u; }
    Pool(int perBlock, int initial)
    {
        n = perBlock;
        head = 0;
        used = 0;
        Init(initial);
    }
    void Init(int c)
    {
        if (n == 0) blocks = new Array<GP(T)>(1, 0);
        else blocks = new Array<GP(T)>(4);
        Grow(c);
    }
    int Grow(int c)
    {
        GP(T) blk = PORT_NEW_ARR(T, c);
        if (!blk) return 0;
        if (!blocks->Add(blk)) return 0;
        T* first;
        T* last;
        T* p = blk;
        for (unsigned i = 0; i < (unsigned)c; i++) {
            if (i == 0) first = p;
            if ((int)i == c - 1) last = p;
            T* nx = p + 1;
            p->next = nx;
            p = nx;
        }
        last->next = head;
        head = first;
        return 1;
    }
    T* Alloc()
    {
        if (!blocks) Init(n);
        if (!head) {
            if (n) {
                if (!Grow(n)) return 0;
            } else {
                return 0;
            }
        }
        T* p = head;
        head = p->next;
        return p;
    }
};

struct Node78 { GP(Node78) next; char pad4[0x78 - 4]; };
struct Node44 { GP(Node44) next; char pad4[0x44 - 4]; };
template <class T> struct ArrayRef {
    GP(Array<GP(T)>) r;
    S32 owns;
    ArrayRef(int cap, int grow, int own = 0)
    {
        r = new Array<GP(T)>(cap, grow, 0);
        owns = own;
    }
};
struct Bank;
struct Sample;
struct Base {
    char pad0[0xcc];
    Base() { MusicStreamQueue__Construct(this); }
};
struct ChannelBase {
    char pad0[0xb0];
    GP(char) vt;
    ChannelBase() { fn_8025FF6C(this); }
};
struct Channel : ChannelBase {
    S32 fb4;
    S32 paused;
    Channel() { vt = lbl_803821D0; }
};
struct List {
    GP(void) head;
    GP(void) tail;
    S32 own;
    S32 count;
    List() { tail = 0; head = 0; own = 1; count = 0; }
};
struct Player : Base {
    Channel dialog;          // +0xcc
    ArrayRef<Bank> banks;    // +0x188
    ArrayRef<Sample> samples;
    Pool<Node78> poolA;      // +0x198
    Pool<Node78> poolB;
    Pool<Node44> poolC;
    List list;               // +0x1c8
    void Init()
    {
        new (static_cast<Base*>(this)) Base;
        new (&dialog) Channel;
        new (&banks) ArrayRef<Bank>(8, 4);
        new (&samples) ArrayRef<Sample>(8, 4);
        new (&poolA) Pool<Node78>(4, 8);
        new (&poolB) Pool<Node78>(8, 16);
        new (&poolC) Pool<Node44>(4, 8);
        new (&list) List;
        banks.r->f14 = 1;
        samples.r->f14 = 1;
        poolA.SetUsed(1);
        poolB.SetUsed(1);
        poolC.SetUsed(1);
        dialog.paused = 0;
        fn_8026014C(this, "music");
        fn_8026014C(&dialog, "dialog");
    }
};
// Constructor: base ("music" channel), "dialog" channel, two owning arrays, three node pools, a list.
extern "C" Player* CSoundMgr_ctor(Player* o) { o->Init(); return o; }
