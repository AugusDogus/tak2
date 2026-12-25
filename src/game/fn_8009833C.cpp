#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void BoneChainSet__DeactivateAll(char*);
extern "C" void BoneChainSet__ActivateAll(char*);
extern "C" void CActor__ChainsActive(char* p, int i) { int r = ts_PopInt(p, i); char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0xc8), 0xa0); if (q) { if (r) BoneChainSet__DeactivateAll(q); else BoneChainSet__ActivateAll(q); } }
