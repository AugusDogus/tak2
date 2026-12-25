#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* Heap_New(unsigned n);
void* fn_802C0E68(void* p);
int VertexBuffer__Configure(void* o, int a, int b, int c);
}
extern "C" int VertexBufferRef__Create(GP(void)* o, int a, int b, int c)
{
    void* m = Heap_New(0x8c);
    void* r = fn_802C0E68(m);
    *o = r;
    VertexBuffer__Configure(r, a, b, c);
}
