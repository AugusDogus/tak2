#include "port/types.h"
#include "game/vtab.h"
extern "C" int BoneChain__HasNameInChain(void* o, int);
struct Sb { char d[0x34]; VS5(a) virtual int Test(int a); };   // vptr at +0x34, slot 5
// True when the object accepts the argument or its sibling (+0x17c) does.
extern "C" int BoneChain__HasNameInSet(char* o, int a)
{
    if (BoneChain__HasNameInChain(o, a)) return 1;
    Sb* s = PORT_F(Sb*, o, 0x17c);
    int r = 0;
    if (s) {
        if (s->Test(a)) r = 1;
    }
    return r;
}
