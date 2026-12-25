#include "port/types.h"
extern "C" {
extern char lbl_8037F724[];
char* dblFindSection(int kind, const char* s, char* r, S32* size);
void* Heap_New(unsigned n);   // operator new
char* TerrainMesh__Construct(void* mem, int a, char* r, char* p, char* name);
}
static inline unsigned Bswap(unsigned v)
{
    unsigned a;
    unsigned r;
    unsigned char* pa = (unsigned char*)&a;
    unsigned char* pr = (unsigned char*)&r;
    a = v;
    pr[0] = pa[3];
    pr[1] = pa[2];
    pr[2] = pa[1];
    pr[3] = pa[0];
    return r;
}
// Loads the named resource, byte-swaps its 32 size words and builds the entry table object.
extern "C" char* TerrainMesh__Load(char* name, int a)
{
    int size;
    char* r = dblFindSection(0x280, lbl_8037F724, name, &size);
    if (!r || !size) return 0;
    for (int i = 0; i < 32; i++) PORT_F(U32, r, i * 4) = Bswap(PORT_F(U32, r, i * 4));
    return TerrainMesh__Construct(Heap_New(0x610), a, r, r + 0x80, name);
}
