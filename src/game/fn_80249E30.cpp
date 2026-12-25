#include "port/types.h"
#include "game/vtab.h"
extern "C" int BoneChain__LinkIfSameRoot(void* o, void* p);
// Inserts the entry into the chain at +0x38 when the base accepts it.
extern "C" int DynamicBoneChain__LinkIfSameRoot(char* o, char* p)
{
    if (BoneChain__LinkIfSameRoot(o, p)) {
        PORT_F(S32, p, 0x38) = PORT_F(S32, o, 0x38);
        PORT_F(char*, o, 0x38) = p;
        return 1;
    }
    return 0;
}
