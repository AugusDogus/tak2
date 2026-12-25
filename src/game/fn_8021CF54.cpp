#include "port/types.h"
struct Y { char pad[0x608]; GP(Y) prev; GP(Y) next; };
struct Z { char pad[0x108]; GP(Z) prev; GP(Z) next; };
struct X {
    S32 id, key; GP(Y) y; GP(Z) z; GP(X) prev; GP(X) next;
};
template <class T> struct List {
    GP(T) head; GP(T) tail; S32 own; S32 count;
    void AddTail(T* n) {
        if (head == 0) {
            tail = n;
            head = n;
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
    char pad[0x70];
    S32 yArg;
    List<Y> ys;
    char pad2[0x10c0 - 0x84];
    S32 zArg;
    List<Z> zs;
    char pad3[0x10e8 - 0x10d4];
    List<X> xs;
};
extern "C" {
Y* TerrainMesh__Load(int, int);
Z* TerrainQuadtree__Load(int, int);
}
// Creates the pair (a, b) with its two parts and appends all three to the lists of the owner.
extern "C" X* fn_8021CF54(O* o, int a, int b) {
    X* n = PORT_NEW(X);
    n->id = a;
    n->key = b;
    Y* y = TerrainMesh__Load(b, o->yArg);
    if (y) o->ys.AddTail(y);
    n->y = y;
    Z* z = TerrainQuadtree__Load(b, o->zArg);
    if (z) o->zs.AddTail(z);
    n->z = z;
    o->xs.AddTail(n);
    return n;
}
