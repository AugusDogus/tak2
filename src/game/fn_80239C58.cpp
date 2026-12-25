#include "port/types.h"
extern "C" {
int fn_8023A764(void* n);
void BoneChain__UpdateForBone(void* n, int a);
}
// Finds the sibling-list node with the id and applies the argument to it.
extern "C" void BoneChainSet__OnBoneUpdated(char* o, int id, int a)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        if (id == fn_8023A764(n)) {
            BoneChain__UpdateForBone(n, a);
            break;
        }
        n = PORT_F(char*, n, 0x17c);
    } while (n);
}
