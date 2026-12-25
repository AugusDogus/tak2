#include "port/types.h"
struct Node { U8 parent, quad, depth, kids[4], nbW, nbE, nbN, nbS; U8 rest[20]; };                                       // 31 bytes
struct Patch { char pad[0x135]; U8 maxDepth; S16 pad136; S32 cap; S32 used; GP(Node) next; GP(Node) nodes; };
static inline int Max(int a, int b) { if (a > b) return a; return b; }
// Child `q` (0..3) of quadtree node `node` of a terrain patch (t; 31-byte nodes at +0x144, used +0x13c of +0x138,
// next free node +0x140, depth limit byte +0x135), created on demand. A node holds its parent (+0), its quadrant
// (+1), its depth (+2), its four children (+3..+6) and its four neighbours (+7..+0xa). A new child gets its two
// outer neighbours by asking the parent's neighbours for their matching children (recursively created); if any of
// those fails the new node is given back. Returns the child index, 0xff for no node, 0x101 when the pool is full
// and 0x102 beyond the depth limit (the largest failure code wins).
extern "C" int fn_8030531C(Patch* t, int node, int q)
{
    if (node == 0xff) return 0xff;
    Node* n = &t->nodes[node];
    if (n->kids[q] != 0xff) return n->kids[q];
    if (t->used == t->cap) return 0x101;
    if (n->depth + 1 > t->maxDepth) return 0x102;
    U8 id = t->used++;
    Node* nn = t->next++;
    n->kids[q] = id;
    nn->parent = node;
    nn->quad = q;
    nn->kids[0] = 0xff;
    nn->kids[1] = 0xff;
    nn->kids[2] = 0xff;
    nn->kids[3] = 0xff;
    nn->depth = n->depth + 1;
    int pq = n->quad;
    int s = node, w = node, e = node, nb = node;
    switch (q) {
    case 1:
        nb = fn_8030531C(t, n->nbN, pq ^ 2);
        e = fn_8030531C(t, n->nbE, pq ^ 1);
        break;
    case 3:
        s = fn_8030531C(t, n->nbS, pq ^ 2);
        e = fn_8030531C(t, n->nbE, pq ^ 1);
        break;
    case 0:
        nb = fn_8030531C(t, n->nbN, pq ^ 2);
        w = fn_8030531C(t, n->nbW, pq ^ 1);
        break;
    case 2:
        s = fn_8030531C(t, n->nbS, pq ^ 2);
        w = fn_8030531C(t, n->nbW, pq ^ 1);
        break;
    }
    if (nb > 0x100 || e > 0x100 || w > 0x100 || s > 0x100) {
        t->next--;
        t->used--;
        n->kids[q] = 0xff;
        return Max(Max(nb, s), Max(w, e));
    }
    nn->nbN = nb;
    nn->nbE = e;
    nn->nbS = s;
    nn->nbW = w;
    return id;
}
