#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803DAF40[];
void* Heap_New(unsigned n);
void* TextureAnim__Init(void* o, int a, int b, int c, int d);
void SList__PushFront(void* l, void* p);
}
extern "C" void* TextureAnim__Create(int a, int b, int c, int d)
{
    void* m = Heap_New(0x30);
    void* o = TextureAnim__Init(m, a, b, c, d);
    SList__PushFront(lbl_803DAF40, o);
    return o;
}
