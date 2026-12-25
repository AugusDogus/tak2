#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* memset(void*, int, unsigned);
extern char lbl_803821D0[];
void Audio__Shutdown(void*);
void StreamQueue__Destroy(void*, int);
void MusicStreamQueue__Destroy(void*, int);
}
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clear, f14;
    ~Ring() { if (data) delete data; }
    void Clear() {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    T*& Get(int i) const {
        Ring<T>* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
    ~RingRef() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) {
                T* x = Get(i);
                if (x) delete x;
            }
        }
        r->Clear();
        delete r;
    }
};
struct Blocks {
    GP(GP(char)) data;
    S32 count;
    ~Blocks() { if (data) delete data; }
    GP(char)& operator[](int i) { return data[i]; }
};
struct Pool {
    GP(void) head;
    S32 step;
    GP(Blocks) blocks;
    S32 fc;
    ~Pool()
    {
        if (blocks) {
            int n = blocks->count;
            for (int i = 0; i < n; i++) delete[] (*blocks)[i];
            delete blocks;
            blocks = 0;
        }
    }
};
struct NodeBase { char pad[0x34]; GP(struct Node) prev; GP(struct Node) next; };
struct Node : NodeBase { VS4(a) virtual ~Node(); };       // vptr at +0x3c
struct Bank { char pad[0x64]; VS3(a) virtual ~Bank(); };  // vptr at +0x64
struct Sample { char pad[4]; };
struct List {
    GP(Node) head;
    GP(Node) tail;
    S32 own;
    S32 count;
    ~List()
    {
        if (own) {
            while (head) {
                Node* n = head;
                head = n->next;
                if (tail == n) tail = n->prev; else n->next->prev = n->prev;
                if (own) { if (n) delete n; }
                else { n->prev = 0; n->next = 0; }
                count--;
            }
        }
    }
};
struct Base { char pad[0xcc]; ~Base() { MusicStreamQueue__Destroy(this, 2); } };
struct Channel {
    char pad[0xb0];
    GP(char) vt;
    char padb4[0xbc - 0xb4];
    ~Channel() { vt = lbl_803821D0; StreamQueue__Destroy(this, 2); }
};
struct Player : Base {
    Channel channel;          // +0xcc
    RingRef<Bank> banks;      // +0x188
    RingRef<Sample> samples;  // +0x190
    Pool poolA;               // +0x198
    Pool poolB;               // +0x1a8
    Pool poolC;               // +0x1b8
    List list;                // +0x1c8
    ~Player() { Audio__Shutdown(this); }
};
// The deleting destructor as g++ 2.95 lays it out: members in reverse order, then the storage if bit 0 is set.
extern "C" void fn_8025B014(Player* o, int flags)
{
    o->~Player();
    if (flags & 1) delete (char*)o;
}
