// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
// Octree node as stored: triangle count, triangles, then one word for every child whose bit is set.
struct Node {
    U16 flags, n;
    U32 w[1];
    U32* Kids() { return (U32*)((char*)this + (n * 4 + 4)); }
    void GetKids(U32* out)
    {
        unsigned f = flags;
        U32* src = Kids();
        for (int j = 0; j < 8; j++, f >>= 1) {
            if (f & 1) out[j] = *src++;
            else out[j] = 0;
        }
    }
};
static inline U32 Swap(U32 in)
{
    U32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
// Converts an octree node and its children from file byte order; base is added to every offset.
extern "C" void fn_80232BF4(Node* h, unsigned base)
{
    {
        U16 in, out;
        char* i = (char*)&in;
        char* o = (char*)&out;
        in = h->n;
        o[0] = i[1];
        o[1] = i[0];
        h->n = out;
        unsigned f = h->flags;
        in = f;
        o[0] = i[1];
        o[1] = i[0];
        h->flags = out;
    }
    U32* tris = h->w;
    for (int i = 0; i < h->n; i++) tris[i] = base + Swap(tris[i]);
    unsigned f = h->flags;
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (f & 1) count++;
        f >>= 1;
    }
    U32* kids = h->Kids();
    for (int i = 0; i < count; i++) kids[i] = base + Swap(kids[i]);
    U32 ch[8];
    h->GetKids(ch);
    for (int i = 0; i < 8; i++)
        if (ch[i]) fn_80232BF4((Node*)ch[i], base);
}
