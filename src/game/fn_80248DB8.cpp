#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8023E884(void* o, int a);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct El { char d[0x6c]; El() {} };
// Base allocation, then the element array (0x6c bytes each, +0x3c); on failure frees the base array and returns 0.
extern "C" int DynamicBoneChain__AllocateBones(char* o, int a)
{
    if (fn_8023E884(o, a)) {
        int n = PORT_F(S32, o, 8);
        El* m = new El[n];
        PORT_F(El*, o, 0x3c) = m;
        if (!m) {
            char* b = PORT_F(char*, o, 0xc);
            if (b) delete[] b;
            PORT_F(El*, o, 0xc) = m;
            return 0;
        }
    }
    return 1;
}
