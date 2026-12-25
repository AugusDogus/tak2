#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void AnimMixer__RemoveAnimation(void* a, void* b, int n);
void Heap_Delete(void* p);   // operator delete
}
struct Ch { char d[0x34]; virtual void Free(int flags); };   // vptr at +0x34, slot 0
// Destructor: releases the child (+0), the buffer (+4/+8) and frees the object when bit 0 of the flags is set.
extern "C" void BoneChainSet__Destroy(char* o, int flags)
{
    Ch* c = PORT_F(Ch*, o, 0);
    if (c) c->Free(3);
    char* b = PORT_F(char*, o, 4);
    if (b) {
        if (PORT_F(S32, o, 8)) AnimMixer__RemoveAnimation(b, o + 8, 0x14);
    }
    if (flags & 1) delete o;
}
