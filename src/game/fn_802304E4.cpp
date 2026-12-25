// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
U32* dblFindSection(int, const char*, void*, S32*);
void* Heap_New(unsigned int);
void* TerrainQuadtree__Construct(void*, int, U32*, U32*);
}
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
static inline void SwapAt(U32* p) { *p = Swap(*p); }
// Loads the named resource, byte-swaps its header and 32 size words and builds the slot object from it.
extern "C" void* TerrainQuadtree__Load(void* file, int arg)
{
    S32 size;
    U32* data = dblFindSection(641, "1000", file, &size);
    if (data == 0) return 0;
    if (size == 0) return 0;
    U32* body = data + 40;
    data[0] = Swap(data[0]);
    for (int i = 0; i < 32; i++)
        SwapAt(&data[1 + i]);
    return TerrainQuadtree__Construct(Heap_New(272), arg, data, body);
}
